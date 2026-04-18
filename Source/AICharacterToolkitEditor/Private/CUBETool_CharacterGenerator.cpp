#include "CUBETool_CharacterGenerator.h"
#include "CUBECharacterData.h"

#include "CUBEBodyTypeDataAsset.h"
#include "CUBEEquipmentDataAsset.h"
#include "CUBEActionDefinition.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetToolsModule.h"
#include "Factories/DataAssetFactory.h"
#include "Misc/MessageDialog.h"
#include "Engine/SkeletalMesh.h"
#include "BehaviorTree/BehaviorTree.h"

/* * ---------------------------------------------------------
 * DataAsset 生成処理
 * ---------------------------------------------------------
 */
void UCUBETool_CharacterGenerator::CreateAICharacterData(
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
)
{
    const FString FolderPath = TEXT("/Game/Data/DataAssets/Characters");
    const FString AssetName = FString::Printf(TEXT("DA_%s"), *CharacterName);
    const FString PackagePath = FolderPath / AssetName;

    // 重複チェック
    if (FindPackage(nullptr, *PackagePath))
    {
        FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(TEXT("Error: Asset already exists!")));
        return;
    }

    // DataAssetファクトリーの設定
    IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();
    UDataAssetFactory* Factory = NewObject<UDataAssetFactory>();
    Factory->SupportedClass = UCUBECharacterData::StaticClass();

    // アセットの生成
    UObject* NewAsset = AssetTools.CreateAsset(AssetName, FolderPath, UCUBECharacterData::StaticClass(), Factory);
    UCUBECharacterData* CharacterData = Cast<UCUBECharacterData>(NewAsset);

    if (CharacterData)
    {
        // 名前，メッシュ，体格，BT
        // 各種パスからアセットをロードしてDAに格納
        CharacterData->CharacterDisplayName = CharacterName;
        CharacterData->CharacterMesh = LoadObject<USkeletalMesh>(nullptr, *MeshPath);
        CharacterData->BodyType = LoadObject<UCUBEBodyTypeDataAsset>(nullptr, *BodyTypePath);
        CharacterData->AIBehavior = LoadObject<UBehaviorTree>(nullptr, *BTPath);

        // 武器，アクション
        CharacterData->DefaultEquipment = EquipmentData;
        CharacterData->InnateActions = ActionDefinitions;

        // 性格
        CharacterData->Proactive = Proactive;
        CharacterData->Conservative = Conservative;
        CharacterData->Rational = Rational;
        CharacterData->Coorperative = Coorperative;

        // 規範の自動設定（仮）

        int32 TotalPersonality = Proactive + Conservative + Rational + Coorperative;

        CharacterData->ActiveNorms = ActiveNorms;

        // 変更をマークしてエディタに保存を促す
        CharacterData->MarkPackageDirty();

        FString Msg = FString::Printf(TEXT("Success! Character Data '%s' created."), *CharacterName);
        FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(Msg));
    }
}