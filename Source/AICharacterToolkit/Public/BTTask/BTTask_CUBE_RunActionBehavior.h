#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_RunBehaviorDynamic.h"
#include "BTTask_CUBE_RunActionBehavior.generated.h"

/*
 * アクション実行タスク
 * Blackboardに保存された ActionCard (DA) から BehaviorTree を取得し、
 * 動的サブツリーとして現在のBTに注入・実行する。
 */
UCLASS()
class AICHARACTERTOOLKIT_API UBTTask_CUBE_RunActionBehavior : public UBTTask_RunBehaviorDynamic
{
    GENERATED_BODY()

public:
    UBTTask_CUBE_RunActionBehavior();

    // 実行対象の ActionCard を保持する Blackboard キー
    UPROPERTY(EditAnywhere, Category = "CUBE|Blackboard")
        FBlackboardKeySelector ActionCardKey;

    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
    virtual FString GetStaticDescription() const override;
};