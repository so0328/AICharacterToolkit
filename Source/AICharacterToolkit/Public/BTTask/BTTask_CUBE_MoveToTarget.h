#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_MoveTo.h"
#include "BTTask_CUBE_MoveToTarget.generated.h"

UCLASS()

class AICHARACTERTOOLKIT_API UBTTask_CUBE_MoveToTarget : public UBTTask_MoveTo
{
    GENERATED_BODY()

public:
    UBTTask_CUBE_MoveToTarget();

    UPROPERTY(EditAnywhere, Category = "CUBE|Blackboard")
        FBlackboardKeySelector ActionRangeKey;

protected:
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};