#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_FindTargetByTag.generated.h"

UCLASS()
class AICHARACTERTOOLKIT_API UBTService_FindTargetByTag : public UBTService
{
    GENERATED_BODY()

public:
    UBTService_FindTargetByTag();

protected:
    virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

    UPROPERTY(EditAnywhere, Category = "AI")
        FName TargetTag = "Target";

    UPROPERTY(EditAnywhere, Category = "AI")
        struct FBlackboardKeySelector TargetActorKey;
};