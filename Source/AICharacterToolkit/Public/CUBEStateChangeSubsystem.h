#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Engine/DataTable.h"
#include "GameplayTagContainer.h"
#include "Interface/CUBEStateChangeInterface.h"
#include "CUBEStateChangeSubsystem.generated.h"

USTRUCT(BlueprintType)
struct FCUBEHitEffectRow : public FTableRowBase
{
    GENERATED_BODY()

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Effect")
            FGameplayTag EffectTag;

        UPROPERTY(EditAnywhere, BlueprintReadwrite, Category = "CUBE|Effect")
        class UParticleSystem* HitEffect;
};

UCLASS()
class AICHARACTERTOOLKIT_API UCUBEStateChangeSubsystem : public UWorldSubsystem, public ICUBEStateChangeInterface
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void ReceiveActionHit(const FHitResult& HitResult, AActor* Instigator, const UCUBEActionDefinition* ActionDef) override;

private:
    UPROPERTY()
        UDataTable* CachedEffectTable;

    UPROPERTY()
        TMap<FGameplayTag, class UParticleSystem*> EffectCache;
};