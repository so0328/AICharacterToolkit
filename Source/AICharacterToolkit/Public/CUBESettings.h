#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "Engine/DataTable.h"
#include "CUBESettings.generated.h"

UCLASS(Config = Game, DefaultConfig, Meta = (DisplayName = "C.U.B.E. Settings"))
class AICHARACTERTOOLKIT_API UCUBESettings : public UDeveloperSettings
{
    GENERATED_BODY()

public:
    UPROPERTY(Config, EditAnywhere, Category = "CUBE|Subsystem", Meta = (RequiredAssetDataTags = "RowStructure=/Script/AICharacterToolkit.CUBEHitEffectRow"))
        TSoftObjectPtr<UDataTable> HitEffectTable;
};