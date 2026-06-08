#include "CUBEStateChangeSubsystem.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystem.h"
#include "DrawDebugHelpers.h"
#include "CUBEActionDefinition.h"
#include "CUBESettings.h"

void UCUBEStateChangeSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);

    const UCUBESettings* Settings = GetDefault<UCUBESettings>();
    if (Settings && !Settings->HitEffectTable.IsNull())
    {
        CachedEffectTable = Settings->HitEffectTable.LoadSynchronous();

        if (CachedEffectTable)
        {
            TArray<FCUBEHitEffectRow*> AllRows;
            CachedEffectTable->GetAllRows<FCUBEHitEffectRow>(TEXT("CUBE_StateChange_InitCache"), AllRows);

            for (const FCUBEHitEffectRow* Row : AllRows)
            {
                if (Row && Row->EffectTag.IsValid() && Row->HitEffect)
                {
                    EffectCache.Add(Row->EffectTag, Row->HitEffect);
                }
            }
        }
    }
}

void UCUBEStateChangeSubsystem::ReceiveActionHit(const FHitResult& HitResult, AActor* Instigator, const UCUBEActionDefinition* ActionDef)
{
    if (!ActionDef || !ActionDef->HitEffectTag.IsValid()) return;

    if (UParticleSystem** FoundEffect = EffectCache.Find(ActionDef->HitEffectTag))
    {
        if (*FoundEffect)
        {
            UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), *FoundEffect, HitResult.ImpactPoint);
        }
    }
}