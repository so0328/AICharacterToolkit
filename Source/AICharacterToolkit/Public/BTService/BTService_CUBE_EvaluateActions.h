#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "BTService_CUBE_EvaluateActions.generated.h"

/*
 * 思考中枢 Service
 * DA (CharacterData) に設定されたアクションカードデッキを評価し、
 * 最適な行動（スコアが最も高いもの）をBlackboardにセットする。
 */
UCLASS()
class AICHARACTERTOOLKIT_API UBTService_CUBE_EvaluateActions : public UBTService_BlackboardBase
{
    GENERATED_BODY()

public:
    UBTService_CUBE_EvaluateActions();

protected:
    virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

    // --- Blackboard Keys ---

    // 最適なアクションカードの保存先
    UPROPERTY(EditAnywhere, Category = "CUBE|Blackboard")
        FBlackboardKeySelector BestActionCardKey;

    // 距離計算の対象となるターゲットアクター
    UPROPERTY(EditAnywhere, Category = "CUBE|Blackboard")
        FBlackboardKeySelector TargetActorKey;

    // 座標移動の対象となるターゲットロケーション
    UPROPERTY(EditAnywhere, Category = "CUBE|Blackboard")
        FBlackboardKeySelector TargetLocationKey;

    // アクションの射程距離
    UPROPERTY(EditAnywhere, Category = "CUBE|Blackboard")
        FBlackboardKeySelector ActionRangeKey;
};