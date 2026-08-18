#include "BTService/BTService_CUBE_EvaluateActions.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "CUBECharacter.h"
#include "CUBEAIController.h"
#include "CUBECharacterData.h"
#include "CUBEActionDefinition.h"
#include "CUBEActionManagerComponent.h"
#include "CUBEVirtualEmulatorComponent.h"
#include "GameplayTagContainer.h"

UBTService_CUBE_EvaluateActions::UBTService_CUBE_EvaluateActions()
{
    NodeName = "CUBE: Evaluate Action Cards";
    bNotifyTick = true;

    // BBキーの型フィルタリング
    BestActionCardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_CUBE_EvaluateActions, BestActionCardKey), UCUBEActionDefinition::StaticClass());
    TargetActorKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_CUBE_EvaluateActions, TargetActorKey), AActor::StaticClass());
    TargetLocationKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_CUBE_EvaluateActions, TargetLocationKey));
    ActionRangeKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_CUBE_EvaluateActions, ActionRangeKey));
}

/* * ---------------------------------------------------------
 * 思考評価処理 (Tick)
 * ---------------------------------------------------------
 */
void UBTService_CUBE_EvaluateActions::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

    UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
    ACUBEAIController* AIController = Cast<ACUBEAIController>(OwnerComp.GetAIOwner());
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

        // --- 前提条件のフィルタリング ---
        bool bCanExecute = true;

        // ①状態の判定（SelfTagCondition）
        if (!Context.Definition->SelfTagCondition.IsEmpty())
        {
            if (!Context.Definition->SelfTagCondition.Matches(ActionManager->ActiveTags))
            {
                bCanExecute = false;
            }
        }

        // ②記憶の判定（MemoryTagCondition)
        if (bCanExecute && !Context.Definition->MemoryTagCondition.IsEmpty())
        {
            FGameplayTagContainer MemoryTags;
            for (const auto& Pair : AIController->ActiveMemories)
            {
                MemoryTags.AddTagFast(Pair.Key);
            }

            if (!Context.Definition->MemoryTagCondition.Matches(MemoryTags))
            {
                bCanExecute = false;
            }
        }

        if (!bCanExecute)
        {
            continue;
        }

        // FEなどでターゲットが指定されていない場合は，BBのターゲットを仮セットする
        if (!Context.TargetActor)
        {
            Context.TargetActor = BBTarget;
        }

        // 基礎スコア計算（性格補正込み）
        float CurrentScore = Context.Definition->CalculateScore(Context);

        // --- 規範07：外部刺激への反応 の適用 ---
        if (OwnerCharacter->CharacterData->ActiveNorms.Contains(ECUBENormType::Norm07))
        {
            // 記憶（刺激）によるスコアブーストとターゲットの自動設定
            float HighestBonusApplied = 0.0f;
            AActor* MotivatingTarget = nullptr;
            FVector MotivatingLocation = FVector(MAX_flt, MAX_flt, MAX_flt);

            // アクションが反応する設定になっている刺激タグをすべてチェック
            for (const auto& Pair : Context.Definition->StimulusScoreBonuses)
            {
                const FGameplayTag& StimulusTag = Pair.Key;
                const float BonusScore = Pair.Value;

                // 記憶の中にその刺激が存在するかどうか
                if (FCUBEMemoryRecordContainer* MemoryContainer = AIController->ActiveMemories.Find(StimulusTag))
                {
                    if (MemoryContainer->Records.Num() > 0)
                    {
                        CurrentScore += BonusScore;

                        // 複数反応した場合は，最も強い刺激を与えた対象をターゲットとして優先する
                        if (BonusScore > HighestBonusApplied)
                        {
                            MotivatingTarget = MemoryContainer->Records[0].TargetActor;
                            MotivatingLocation = MemoryContainer->Records[0].LastKnownLocation;
                        }
                    }
                }
            }

            // 記憶からのブーストによってターゲットが見つかった場合，Contextの宛先を上書きする
            if (MotivatingTarget)
            {
                Context.TargetActor = MotivatingTarget;
            }
            if (MotivatingLocation.X != MAX_flt)
            {
                Context.TargetLocation = MotivatingLocation;
            }
        }

        // --- 規範02：単一動作継続の回避（飽き）の適用 ---
        if (OwnerCharacter->CharacterData->ActiveNorms.Contains(ECUBENormType::Norm02))
        {
            float TotalBoredomPenalty = 0.0f;
            for (const FGameplayTag Tag : Context.Definition->IdentityTags)
            {
                if (float* Penalty = AIController->ExpLog.Find(Tag))
                {
                        TotalBoredomPenalty += *Penalty;
                }
            }
            CurrentScore -= TotalBoredomPenalty;
        }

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

    // 暇かどうかの判定：最高スコアをAIControllerに投げる
    AIController->NotifyCoreScore(HighestScore);

    // スコア降順でソートして提出
    TempLogs.Sort([](const FCUBEThoughtLogData& A, const FCUBEThoughtLogData& B) {
        return A.Score > B.Score;
        });

    OwnerCharacter->UpdateThoughtLogs(TempLogs);

    // Blackboardの更新とサブツリーの切り替え
    UCUBEActionDefinition* CurrentBestDef = Cast<UCUBEActionDefinition>(BlackboardComp->GetValueAsObject(BestActionCardKey.SelectedKeyName));

    if (CurrentBestDef == nullptr && BestContext.Definition != nullptr)
    {
        BlackboardComp->SetValueAsObject(BestActionCardKey.SelectedKeyName, (UObject*)BestContext.Definition);

        // --- TargetActorの処理 ---
        // 最終的に選ばれたカードの「宛先」をBlackboardのTargetActorキーに同期させる
        if (BestContext.TargetActor)
        {
            BlackboardComp->SetValueAsObject(TargetActorKey.SelectedKeyName, BestContext.TargetActor);
        }
        else
        {
            // ターゲットを持たないアクションが選ばれた場合は、過去のターゲットを引き継がないように空にする
            BlackboardComp->ClearValue(TargetActorKey.SelectedKeyName);
        }

        // --- TargetLocationの処理 ---
        if (BestContext.HasValidLocation())
        {
            BlackboardComp->SetValueAsVector(TargetLocationKey.SelectedKeyName, BestContext.TargetLocation);
        }
        else
        {
            BlackboardComp->ClearValue(TargetLocationKey.SelectedKeyName);
        }

        // --- ActionRange の処理 ---
        if (BestContext.Definition)
        {
            BlackboardComp->SetValueAsFloat(ActionRangeKey.SelectedKeyName, BestContext.Definition->MaxRange);
        }
        else
        {
            BlackboardComp->ClearValue(ActionRangeKey.SelectedKeyName);
        }

        // 動的ビヘイビアツリーへの注入
        FGameplayTag SlotTag = FGameplayTag::RequestGameplayTag(TEXT("CUBE.ActionSlot"));
        OwnerComp.SetDynamicSubtree(SlotTag, BestContext.Definition->ActionBehavior);

        // アクションの決定を通知する
        ActionManager->CurrentActiveAction = BestContext;
    }
}