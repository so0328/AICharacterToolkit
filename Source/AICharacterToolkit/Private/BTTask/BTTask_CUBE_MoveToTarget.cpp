#include "BTTask/BTTask_CUBE_MoveToTarget.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_CUBE_MoveToTarget::UBTTask_CUBE_MoveToTarget()
{
    NodeName = "Move To Target (Dynamic Range)";

    bCreateNodeInstance = true;

    ActionRangeKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_CUBE_MoveToTarget, ActionRangeKey));
}

EBTNodeResult::Type UBTTask_CUBE_MoveToTarget::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    UBlackboardComponent* BBComp = OwnerComp.GetBlackboardComponent();
    if (BBComp)
    {
        AcceptableRadius = BBComp->GetValueAsFloat(ActionRangeKey.SelectedKeyName);
    }

    return Super::ExecuteTask(OwnerComp, NodeMemory);
}