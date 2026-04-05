#include "BTService/BTService_CUBE_EvaluateActions.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "CUBECharacter.h"
#include "CUBECharacterData.h" // デッキの取得に必要
#include "CUBEActionDefinition.h"
#include "CUBEActionManagerComponent.h"
#include "GameplayTagContainer.h"
#include "CUBEVirtualEmulatorComponent.h"

UBTService_CUBE_EvaluateActions::UBTService_CUBE_EvaluateActions()
{
    NodeName = "CUBE: Evaluate Action Cards";
    bNotifyTick = true;

    // BBキーの型フィルタリング
    BestActionCardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_CUBE_EvaluateActions, BestActionCardKey), UCUBEActionDefinition::StaticClass());
    TargetActorKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_CUBE_EvaluateActions, TargetActorKey), AActor::StaticClass());
}

/* * ---------------------------------------------------------
 * 思考評価処理 (Tick)
 * ---------------------------------------------------------
 */
void UBTService_CUBE_EvaluateActions::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

    UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
    AAIController* AIController = OwnerComp.GetAIOwner();
    if (!BlackboardComp || !AIController) return;

    ACUBECharacter* OwnerCharacter = Cast<ACUBECharacter>(AIController->GetPawn());

    // キャラクターDAがセットされていない場合は評価不可
    if (!OwnerCharacter || !OwnerCharacter->CharacterData) return;

    // ActionManagerの取得
    UCUBEActionManagerComponent* ActionManager = OwnerCharacter->ActionManager;
    if (!ActionManager) return;

    // 思考前のクリーンアップ：有効期限の切れたFEアクションを破棄する
    ActionManager->CleanUpExpiredActions();

    // ブラックボードからターゲットを取得する
    AActor* BBTarget = Cast<AActor>(BlackboardComp->GetValueAsObject(TargetActorKey.SelectedKeyName));

    // 最適なContextを保持する変数
    FCUBEActionContext BestContext;
    float HighestScore = -1.0f;

    TArray<FCUBEThoughtLogData> TempLogs;
    UCUBEVirtualEmulatorComponent* Emulator = OwnerCharacter->FindComponentByClass<UCUBEVirtualEmulatorComponent>();

    for (FCUBEActionContext& Context : ActionManager->ActiveActionDeck)
    {
        if (!Context.Definition) continue;

        // FEなどでターゲットが指定されていない場合は，BBのターゲットを仮セットする
        if (!Context.TargetActor)
        {
            Context.TargetActor = BBTarget;
        }

        // スコア計算
        float CurrentScore = Context.Definition->CalculateScore(Context);

        // 幻覚（スコア上書き）の適用
        if (Emulator)
        {
            if (FCUBEScoreOverrideData* OverrideData = Emulator->ScoreOverrides.Find(Context.Definition->ActionName))
            {
                if (OverrideData->bIsActive)
                {
                    CurrentScore = OverrideData->OverrideScore;
                }
            }
        }

        TempLogs.Add(FCUBEThoughtLogData(Context.Definition->ActionName, CurrentScore));

        // 最高スコアの更新
        if (CurrentScore > HighestScore)
        {
            HighestScore = CurrentScore;
            BestContext = Context;
        }
    }

    // スコア降順でソートして提出
    TempLogs.Sort([](const FCUBEThoughtLogData& A, const FCUBEThoughtLogData& B) {
        return A.Score > B.Score;
        });

    OwnerCharacter->UpdateThoughtLogs(TempLogs);

    // Blackboardの更新とサブツリーの切り替え
    UCUBEActionDefinition* CurrentBestDef = Cast<UCUBEActionDefinition>(BlackboardComp->GetValueAsObject(BestActionCardKey.SelectedKeyName));

    if (BestContext.Definition != CurrentBestDef)
    {
        BlackboardComp->SetValueAsObject(BestActionCardKey.SelectedKeyName, (UObject*)BestContext.Definition);

        if (BestContext.Definition && BestContext.Definition->ActionBehavior)
        {
            // 動的サブツリーへの注入
            FGameplayTag SlotTag = FGameplayTag::RequestGameplayTag(TEXT("CUBE.ActionSlot"));
            OwnerComp.SetDynamicSubtree(SlotTag, BestContext.Definition->ActionBehavior);
        }
    }

    // アクションの決定を通知する
    ActionManager->CurrentActiveAction = BestContext;
}