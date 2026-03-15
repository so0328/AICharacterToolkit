#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_DebugPrintAction.generated.h"

/**
 * Blackboardにセットされている UActionCard の ActionName を画面に表示するデバッグ用Task
 */
UCLASS()
class AICHARACTERTOOLKIT_API UBTTask_DebugPrintAction : public UBTTask_BlackboardBase
{
    GENERATED_BODY()

public:
    UBTTask_DebugPrintAction();

protected:
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

    // エディタ上でノードに表示される説明文
    virtual FString GetStaticDescription() const override;
};