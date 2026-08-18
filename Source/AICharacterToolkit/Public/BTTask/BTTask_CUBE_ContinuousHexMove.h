#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "CUBEHexTypes.h"
#include "BTTask_CUBE_ContinuousHexMove.generated.h"

struct FContinuousHexMoveTaskMemory
{
    TWeakObjectPtr<class ACUBEAIController> CachedAIController;
    TWeakObjectPtr<class ACUBECharacter> CachedCharacter;
    TWeakObjectPtr<class UCUBEActionManagerComponent> CachedActionManager;
};

UCLASS()
class AICHARACTERTOOLKIT_API UBTTask_CUBE_ContinuousHexMove : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UBTTask_CUBE_ContinuousHexMove();

    UPROPERTY(EditAnywhere, Category = "CUBE|Move")
        float AcceptableRadius = 100.0f;

    virtual uint16 GetInstanceMemorySize() const override;

protected:
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
    virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

private:
    bool FindBestNextHexStep(class ACUBEAIController* AIController, class ACUBECharacter* Character, FVector TargetDestination, FVector& OutNextStepLocation);
};