#include "BTTask/BTTask_CUBE_ClearActionState.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "CUBECharacter.h"
#include "CUBECharacterData.h"
#include "CUBEAIController.h"
#include "CUBEActionDefinition.h"
#include "CUBEActionManagerComponent.h"

UBTTask_CUBE_ClearActionState::UBTTask_CUBE_ClearActionState()
{
    NodeName = "CUBE: Clear Action State";
}

EBTNodeResult::Type UBTTask_CUBE_ClearActionState::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    ACUBEAIController* AIController = Cast<ACUBEAIController>(OwnerComp.GetAIOwner());
    if (!AIController) return EBTNodeResult::Failed;

    ACUBECharacter* OwnerCharacter = Cast<ACUBECharacter>(AIController->GetPawn());
    if (!OwnerCharacter) return EBTNodeResult::Failed;

    UCUBEActionManagerComponent* ActionManager = OwnerCharacter->ActionManager;
    if (!ActionManager) return EBTNodeResult::Failed;

    if (AIController && OwnerCharacter->CharacterData && OwnerCharacter->CharacterData->ActiveNorms.Contains(ECUBENormType::Norm02))
    {
        if (const UCUBEActionDefinition* CompletedAction = ActionManager->CurrentActiveAction.Definition)
        {
            float PenaltyVal = OwnerCharacter->CharacterData->BoredomPenaltyValue;
            float RecoveryVal = OwnerCharacter->CharacterData->BoredomRecoveryValue;
            TMap<FGameplayTag, float>& Memory = AIController->ExpLog;

            TArray<FGameplayTag> KeysToRemove;

            // 既存の記憶マップ全体を更新
            for (auto& Pair : Memory)
            {
                // 今回実行したアクションに含まれるタグなら飽きを加算
                if (CompletedAction->IdentityTags.HasTagExact(Pair.Key))
                {
                    Pair.Value += PenaltyVal;
                }
                // それ以外のタグはクールダウン
                else
                {
                    Pair.Value -= RecoveryVal;
                    if (Pair.Value <= 0.0f)
                    {
                        KeysToRemove.Add(Pair.Key);
                    }
                }
            }

            // 今回初めて実行され，まだ記憶にないタグを新規登録
            for (const FGameplayTag& Tag : CompletedAction->IdentityTags)
            {
                if (!Memory.Contains(Tag))
                {
                    Memory.Add(Tag, PenaltyVal);
                }
            }

            // 飽きが完全に抜けた記憶の削除
            for (const FGameplayTag& Key : KeysToRemove)
            {
                Memory.Remove(Key);
            }
        }
    }

    // Managerの現在のアクション枠に空の構造体を上書きする
    ActionManager->CurrentActiveAction = FCUBEActionContext();

    // ブラックボードを空にする
    if (UBlackboardComponent* BBComp = OwnerComp.GetBlackboardComponent())
    {
        BBComp->ClearValue(ActiveActionKey.SelectedKeyName);
    }

    // 片付け完了をシステムに報告
    return EBTNodeResult::Succeeded;
}