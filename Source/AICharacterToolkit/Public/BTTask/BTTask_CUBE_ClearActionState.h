#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_CUBE_ClearActionState.generated.h"

/*
 * Managerの CurrentActiveAction を空にし、状態をリセットする。
 */
UCLASS()
class AICHARACTERTOOLKIT_API UBTTask_CUBE_ClearActionState : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UBTTask_CUBE_ClearActionState();

    UPROPERTY(EditAnywhere, Category = "CUBE|Blackboard")
        FBlackboardKeySelector ActiveActionKey;

protected:
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};