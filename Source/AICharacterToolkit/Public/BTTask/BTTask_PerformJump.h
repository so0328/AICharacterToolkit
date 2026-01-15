#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_PerformJump.generated.h"

UCLASS()
class AICHARACTERTOOLKIT_API UBTTask_PerformJump : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UBTTask_PerformJump();
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};