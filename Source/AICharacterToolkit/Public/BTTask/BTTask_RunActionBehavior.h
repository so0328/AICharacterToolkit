#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_RunBehaviorDynamic.h"
#include "BTTask_RunActionBehavior.generated.h"

/**
 * C.U.B.E. ツール専用ノード
 * Blackboardに保存された UBehaviorTree を読み込み、その場で動的に実行する
 */
UCLASS()
class AICHARACTERTOOLKIT_API UBTTask_RunActionBehavior : public UBTTask_RunBehaviorDynamic
{
    GENERATED_BODY()

public:
    UBTTask_RunActionBehavior();

    // エディタ上で指定するBlackboardのキー
    UPROPERTY(EditAnywhere, Category = "Blackboard")
        FBlackboardKeySelector BehaviorAssetKey;

    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
    virtual FString GetStaticDescription() const override;
};