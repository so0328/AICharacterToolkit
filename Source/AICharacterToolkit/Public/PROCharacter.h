#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PROCharacter.generated.h"

class UBehaviorTree;

UCLASS()
class AICHARACTERTOOLKIT_API APROCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    APROCharacter();

    // ツールからここにBTをセットします
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
        UBehaviorTree* AIBehavior;

    // 将来的な拡張（視界の開始位置など）のために用意
    virtual void PossessedBy(AController* NewController) override;

    virtual void BeginPlay() override;
};