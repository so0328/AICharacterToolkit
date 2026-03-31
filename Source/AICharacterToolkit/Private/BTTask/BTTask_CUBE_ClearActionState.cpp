#include "BTTask/BTTask_CUBE_ClearActionState.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "AIController.h"
#include "CUBECharacter.h"
#include "CUBEActionManagerComponent.h"

UBTTask_CUBE_ClearActionState::UBTTask_CUBE_ClearActionState()
{
    NodeName = "CUBE: Clear Action State";
}

EBTNodeResult::Type UBTTask_CUBE_ClearActionState::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AAIController* AIController = OwnerComp.GetAIOwner();
    if (!AIController) return EBTNodeResult::Failed;

    ACUBECharacter* CUBEChar = Cast<ACUBECharacter>(AIController->GetPawn());
    if (!CUBEChar) return EBTNodeResult::Failed;

    UCUBEActionManagerComponent* ActionManager = CUBEChar->ActionManager;
    if (!ActionManager) return EBTNodeResult::Failed;

    // Managerの現在のアクション枠を空（Null）にリセットする
    ActionManager->CurrentActiveAction = nullptr;

    // 片付け完了をシステムに報告
    return EBTNodeResult::Succeeded;
}