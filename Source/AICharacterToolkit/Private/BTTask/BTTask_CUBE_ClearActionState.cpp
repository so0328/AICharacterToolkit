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

    ACUBECharacter* OwnerCharacter = Cast<ACUBECharacter>(AIController->GetPawn());
    if (!OwnerCharacter) return EBTNodeResult::Failed;

    UCUBEActionManagerComponent* ActionManager = OwnerCharacter->ActionManager;
    if (!ActionManager) return EBTNodeResult::Failed;

    // Managerの現在のアクション枠に空の構造体を上書きする
    ActionManager->CurrentActiveAction = FCUBEActionContext();

    // 片付け完了をシステムに報告
    return EBTNodeResult::Succeeded;
}