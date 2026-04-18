#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameplayTagContainer.h"
#include "CUBETool_ObjectGenerator.generated.h"

class UCUBEActionDefinition;

UCLASS()
class AICHARACTERTOOLKITEDITOR_API UCUBETool_ObjectGenerator : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "CUBE|Tool|Generator")
        static void CreateFEODataAsset(
            FString ObjectName, FString MeshPath, float DetectionRadius,
            FGameplayTagQuery FilterQuery, const TArray<UCUBEActionDefinition*>& AffordanceActions
        );
};