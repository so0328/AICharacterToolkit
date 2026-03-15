#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "BTService_EvaluateActions.generated.h"

/**
 * C.U.B.E. 思考中枢 Service
 * 所持しているアクションカードを評価し、最適な行動をBlackboardにセットする
 */
UCLASS()
class AICHARACTERTOOLKIT_API UBTService_EvaluateActions : public UBTService_BlackboardBase
{
    GENERATED_BODY()

public:
    UBTService_EvaluateActions();

protected:
    virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

    // Blackboardのキー指定用（最適なカードの保存先）
    UPROPERTY(EditAnywhere, Category = "Blackboard")
        FBlackboardKeySelector BestActionCardKey;

    // Blackboardのキー指定用（距離計算のためのターゲット）
    UPROPERTY(EditAnywhere, Category = "Blackboard")
        FBlackboardKeySelector TargetActorKey;
};