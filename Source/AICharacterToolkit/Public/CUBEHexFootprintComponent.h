#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "CUBEHexTypes.h"
#include "Engine/EngineTypes.h"
#include "CUBEHexFootprintComponent.generated.h"

UCLASS(ClassGroup=(CUBE), meta=(BlueprintSpawnableComponent))
class AICHARACTERTOOLKIT_API UCUBEHexFootprintComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UCUBEHexFootprintComponent();

protected:
    virtual void BeginPlay() override;

public:
    // どのような種類の足跡（痕跡）を残すか
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Footprint")
        FGameplayTag BaseFootprintTag;

    // 足跡の書き込み強度（デフォルト：100）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Footprint")
        float FootprintStrength;

private:
    // 前回足跡を記録したHexマスのインデックス
    FCUBEHexIndex LastVisitedHex;

    // Actorの物理的な移動を検知するためのフック関数
    void OnActorMoved(USceneComponent* UpdatedComponent, EUpdateTransformFlags UpdateFlags, ETeleportType Teleport);
};