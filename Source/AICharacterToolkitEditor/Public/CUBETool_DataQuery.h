#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "CUBETool_DataQuery.generated.h"

class UCUBECharacterData;
class UCUBEEquipmentDataAsset;
class UCUBEActionDefinition;
class UCUBEBodyTypeDataAsset;

UCLASS()
class AICHARACTERTOOLKITEDITOR_API UCUBETool_DataQuery : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "CUBE|DataQuery")
        static TArray<UCUBECharacterData*> GetAllChracterDataAssets();

    UFUNCTION(BlueprintCallable, Category = "CUBE|DataQuery")
        static TArray<UCUBEActionDefinition*> GetAllActionDefinitions();

    UFUNCTION(BlueprintCallable, Category = "CUBE|DataQuery")
        static TArray<UCUBEBodyTypeDataAsset*> GetAllBodyTypeDataAssets();

    UFUNCTION(BlueprintCallable, Category = "CUBE|DataQuery")
        static TArray<UCUBEEquipmentDataAsset*> GetAllEquipmentDataAssets();
};