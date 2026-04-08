#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_CUBE_FindWanderLocation.generated.h"

UCLASS()
class AICHARACTERTOOLKIT_API UBTTask_CUBE_FindWanderLocation : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UBTTask_CUBE_FindWanderLocation();

protected:
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

public:
    // å©Ç¬ÇØÇΩñ⁄ïWç¿ïWÇäiî[Ç∑ÇÈBlackboard Key
    UPROPERTY(EditAnywhere, Category = "CUBE|Blackboard")
        FBlackboardKeySelector TargetLocationKey;

    // äÓñ{ÇÃíTçıîºåa
    UPROPERTY(EditAnywhere, Category = "CUBE|Wander")
        float BaseRadius = 500.0f;
};