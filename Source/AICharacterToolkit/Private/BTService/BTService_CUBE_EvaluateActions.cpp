#include "BTService/BTService_CUBE_EvaluateActions.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "CUBECharacter.h"
#include "CUBECharacterData.h" // デッキの取得に必要
#include "CUBEActionCard.h"
#include "CUBEActionManagerComponent.h"
#include "GameplayTagContainer.h"
#include "CUBEVirtualEmulatorComponent.h"

UBTService_CUBE_EvaluateActions::UBTService_CUBE_EvaluateActions()
{
    NodeName = "CUBE: Evaluate Action Cards";
    bNotifyTick = true;

    // BBキーの型フィルタリング
    BestActionCardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_CUBE_EvaluateActions, BestActionCardKey), UCUBEActionCard::StaticClass());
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

    ACUBECharacter* CUBEChar = Cast<ACUBECharacter>(AIController->GetPawn());

    // データ駆動：DAがセットされていない場合は評価不可
    if (!CUBEChar || !CUBEChar->CharacterData) return;

    // ActionManagerの取得
    UCUBEActionManagerComponent* ActionManager = CUBEChar->ActionManager;
    if (!ActionManager) return;

    // コンテキストの構築
    FCUBEScoreContext Context;
    Context.OwnerActor = CUBEChar;
    Context.TargetActor = Cast<AActor>(BlackboardComp->GetValueAsObject(TargetActorKey.SelectedKeyName));

    if (Context.TargetActor)
    {
        Context.DistanceToTarget = CUBEChar->GetDistanceTo(Context.TargetActor);
    }

    // 最適カードの探索
    UCUBEActionCard* BestCard = nullptr;
    float HighestScore = -1.0f;

    // Managerからアクションデッキを取得
    const TArray<TObjectPtr<UCUBEActionCard>>& Deck = ActionManager->ActiveActionDeck;
    // const TArray<TObjectPtr<UCUBEActionCard>>& Deck = CUBEChar->CharacterData->InnateActions;
    TArray<FCUBEThoughtLogData> TempLogs;

    // エミュレーターの取得
    UCUBEVirtualEmulatorComponent* Emulator = CUBEChar->FindComponentByClass<UCUBEVirtualEmulatorComponent>();

    for (UCUBEActionCard* Card : Deck)
    {
        if (!Card) continue;

        float CurrentScore = Card->CalculateScore(Context);

        // 幻覚（スコア上書き）の適用
        if (Emulator)
        {
            if (FCUBEScoreOverrideData* OverrideData = Emulator->ScoreOverrides.Find(Card->ActionName))
            {
                if (OverrideData->bIsActive)
                {
                    CurrentScore = OverrideData->OverrideScore;
                }
            }
        }

        TempLogs.Add(FCUBEThoughtLogData(Card->ActionName, CurrentScore));

        if (CurrentScore > HighestScore)
        {
            HighestScore = CurrentScore;
            BestCard = Card;
        }
    }

    // スコア降順でソートして提出
    TempLogs.Sort([](const FCUBEThoughtLogData& A, const FCUBEThoughtLogData& B) {
        return A.Score > B.Score;
        });

    CUBEChar->UpdateThoughtLogs(TempLogs);

    // Blackboardの更新とサブツリーの切り替え
    UCUBEActionCard* CurrentBest = Cast<UCUBEActionCard>(BlackboardComp->GetValueAsObject(BestActionCardKey.SelectedKeyName));

    if (BestCard != CurrentBest)
    {
        BlackboardComp->SetValueAsObject(BestActionCardKey.SelectedKeyName, BestCard);

        if (BestCard && BestCard->ActionBehavior)
        {
            // 動的サブツリーへの注入
            FGameplayTag SlotTag = FGameplayTag::RequestGameplayTag(TEXT("CUBE.ActionSlot"));
            OwnerComp.SetDynamicSubtree(SlotTag, BestCard->ActionBehavior);
        }
    }

    // アクションの決定を通知する
    ActionManager->CurrentActiveAction = BestCard;
}