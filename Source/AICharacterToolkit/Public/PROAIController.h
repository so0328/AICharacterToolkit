#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "PROAIController.generated.h"

UCLASS()
class AICHARACTERTOOLKIT_API APROAIController : public AAIController
{
    GENERATED_BODY()

public:
    APROAIController();

protected:
    // AIがキャラクターに取り憑いた瞬間に呼ばれる
    virtual void OnPossess(APawn* InPawn) override;

    // 視覚・聴覚をつかさどるコンポーネント
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
        UAIPerceptionComponent* AIPerceptionComp;
};