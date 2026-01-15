#include "BTTask/BTTask_PerformJump.h"
#include "GameFramework/Character.h"
#include "AIController.h"

UBTTask_PerformJump::UBTTask_PerformJump()
{
    NodeName = "Perform Jump";
}

EBTNodeResult::Type UBTTask_PerformJump::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AAIController* AIC = OwnerComp.GetAIOwner();
    if (!AIC) return EBTNodeResult::Failed;

    ACharacter* Character = Cast<ACharacter>(AIC->GetPawn());
    if (!Character) return EBTNodeResult::Failed;

    Character->Jump(); // ÉWÉÉÉìÉvÅI

    return EBTNodeResult::Succeeded;
}