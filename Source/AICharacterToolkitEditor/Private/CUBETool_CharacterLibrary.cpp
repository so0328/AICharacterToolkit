#include "CUBETool_CharacterLibrary.h"
#include "CUBECharacterData.h"

#include "CUBEBodyTypeDataAsset.h"
#include "CUBEWeaponDataAsset.h"
#include "CUBEActionCard.h"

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
void UCUBETool_CharacterLibrary::CreateAICharacterData(
    FString CharacterName,
    FString MeshPath,
    FString BodyTypePath,
    FString BTPath,
    UCUBEWeaponDataAsset* WeaponData,
    const TArray<UCUBEActionCard*>& ActionCards)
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
        // 各種パスからアセットをロードしてDAに格納
        CharacterData->CharacterDisplayName = CharacterName;
        CharacterData->CharacterMesh = LoadObject<USkeletalMesh>(nullptr, *MeshPath);
        CharacterData->BodyType = LoadObject<UCUBEBodyTypeDataAsset>(nullptr, *BodyTypePath);
        CharacterData->AIBehavior = LoadObject<UBehaviorTree>(nullptr, *BTPath);

        // オブジェクト参照をそのまま格納
        CharacterData->DefaultWeapon = WeaponData;
        CharacterData->ActionDeck = ActionCards;

        // 変更をマークしてエディタに保存を促す
        CharacterData->MarkPackageDirty();

        FString Msg = FString::Printf(TEXT("Success! Character Data '%s' created."), *CharacterName);
        FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(Msg));
    }
}

/* * ---------------------------------------------------------
 * アセット取得処理
 * ---------------------------------------------------------
 */
TArray<UCUBEActionCard*> UCUBETool_CharacterLibrary::GetAllActionCards()
{
    TArray<UCUBEActionCard*> Result;
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");

    FARFilter Filter;
    Filter.ClassPaths.Add(UCUBEActionCard::StaticClass()->GetClassPathName());
    Filter.bRecursiveClasses = true;

    TArray<FAssetData> AssetList;
    AssetRegistryModule.Get().GetAssets(Filter, AssetList);

    AssetList.Sort([](const FAssetData& A, const FAssetData& B) {
        return A.AssetName.LexicalLess(B.AssetName);
        });

    for (const FAssetData& AssetData : AssetList)
    {
        // UCUBEActionCard にキャストする
        if (UCUBEActionCard* Card = Cast<UCUBEActionCard>(AssetData.GetAsset()))
        {
            Result.Add(Card);
        }
    }

    return Result;
}

TArray<UCUBEBodyTypeDataAsset*> UCUBETool_CharacterLibrary::GetAllBodyTypeDataAssets()
{
    TArray<UCUBEBodyTypeDataAsset*> Result;
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");

    FARFilter Filter;
    Filter.ClassPaths.Add(UCUBEBodyTypeDataAsset::StaticClass()->GetClassPathName());
    Filter.bRecursiveClasses = true;

    TArray<FAssetData> AssetList;
    AssetRegistryModule.Get().GetAssets(Filter, AssetList);

    // アセット名（アルファベット順）でソート
    AssetList.Sort([](const FAssetData& A, const FAssetData& B) {
        return A.AssetName.LexicalLess(B.AssetName);
        });

    for (const FAssetData& AssetData : AssetList)
    {
        if (UCUBEBodyTypeDataAsset* BodyTypeData = Cast<UCUBEBodyTypeDataAsset>(AssetData.GetAsset()))
        {
            Result.Add(BodyTypeData);
        }
    }

    return Result;
}

TArray<UCUBEWeaponDataAsset*> UCUBETool_CharacterLibrary::GetAllWeaponDataAssets()
{
    TArray<UCUBEWeaponDataAsset*> Result;
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");

    FARFilter Filter;
    Filter.ClassPaths.Add(UCUBEWeaponDataAsset::StaticClass()->GetClassPathName());
    Filter.bRecursiveClasses = true;

    TArray<FAssetData> AssetList;
    AssetRegistryModule.Get().GetAssets(Filter, AssetList);

    // アセット名（アルファベット順）でソート
    AssetList.Sort([](const FAssetData& A, const FAssetData& B) {
        return A.AssetName.LexicalLess(B.AssetName);
        });

    for (const FAssetData& AssetData : AssetList)
    {
        if (UCUBEWeaponDataAsset* WeaponData = Cast<UCUBEWeaponDataAsset>(AssetData.GetAsset()))
        {
            Result.Add(WeaponData);
        }
    }

    return Result;
}