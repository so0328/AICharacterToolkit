#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "CUBETool_CharacterLibrary.generated.h"

class UCUBECharacterData;
class UCUBEEquipmentDataAsset;
class UCUBEActionDefinition;
class UAIBodyTypeDataAsset;
class UBehaviorTree;
class USkeletalMesh;

/*
 * ツールUI用のユーティリティライブラリ
 * UIからの入力を受け取り、データ駆動用の DataAsset を生成・保存する
 */
UCLASS()
class AICHARACTERTOOLKITEDITOR_API UCUBETool_CharacterLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    /*
     * ツールUIの情報を元に、キャラクター定義用 DataAsset (UCUBECharacterData) を生成して保存する
     */
    UFUNCTION(BlueprintCallable, Category = "CUBE|Tool")
        static void CreateAICharacterData(
            FString CharacterName,
            FString MeshPath,
            FString BodyTypePath,
            FString BTPath,
            UCUBEEquipmentDataAsset* EquipmentData,
            const TArray<UCUBEActionDefinition*>& ActionDefinitions,
            int32 Proactive,
            int32 Conservative,
            int32 Rational,
            int32 Coorperative,
            TSet<ECUBENormType> ActiveNorms
        );

    // プロジェクト内のすべてのキャラクターデータを取得する
    UFUNCTION(BlueprintCallable, Category = "CUBE|Data")
        static TArray<UCUBECharacterData*> GetAllChracterDataAssets();

    // プロジェクト内のすべてのアクションデータを取得する
    UFUNCTION(BlueprintCallable, Category = "CUBE|Data")
        static TArray<UCUBEActionDefinition*> GetAllActionDefinitions();

    // プロジェクト内のすべての体格データ(DA)を取得する
    UFUNCTION(BlueprintCallable, Category = "CUBE|Data")
        static TArray<UCUBEBodyTypeDataAsset*> GetAllBodyTypeDataAssets();

    // プロジェクト内のすべての武器データ(DA)を取得する
    UFUNCTION(BlueprintCallable, Category = "CUBE|Data")
        static TArray<UCUBEEquipmentDataAsset*> GetAllEquipmentDataAssets();
};