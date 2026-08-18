#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "CUBEHexSpaceVisualizer.generated.h"

UCLASS()
class AICHARACTERTOOLKIT_API ACUBEHexSpaceVisualizer : public AActor
{
    GENERATED_BODY()

public:
    ACUBEHexSpaceVisualizer();

    virtual void Tick(float DeltaTime) override;

#if WITH_EDITOR
    virtual bool ShouldTickIfViewportsOnly() const override { return true; }
#endif

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Debug")
        bool bActive = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Debug")
        bool bShowEmptyCells = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Debug")
        float VisualizeRadius = 2000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Debug")
        TMap<FGameplayTag, FColor> FactColorMap;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|DEbug")
        FColor DefaultFactColor = FColor::Orange;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Debug")
        FColor EmptyCellColor = FColor(50, 50, 50, 255);
};