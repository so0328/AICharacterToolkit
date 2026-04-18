#include "CUBETool_DataQuery.h"
#include "CUBECharacterData.h"
#include "CUBEBodyTypeDataAsset.h"
#include "CUBEEquipmentDataAsset.h"
#include "CUBEActionDefinition.h"
#include "AssetRegistry/AssetRegistryModule.h"

TArray<UCUBECharacterData*> UCUBETool_DataQuery::GetAllChracterDataAssets()
{
    TArray<UCUBECharacterData*> Result;
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    FARFilter Filter;
    Filter.ClassPaths.Add(UCUBECharacterData::StaticClass()->GetClassPathName());
    Filter.bRecursiveClasses = true;

    TArray<FAssetData> AssetList;
    AssetRegistryModule.Get().GetAssets(Filter, AssetList);
    AssetList.Sort([](const FAssetData& A, const FAssetData& B) { return A.AssetName.LexicalLess(B.AssetName); });

    for (const FAssetData& AssetData : AssetList)
    {
        if (UCUBECharacterData* CharacterData = Cast<UCUBECharacterData>(AssetData.GetAsset())) Result.Add(CharacterData);
    }
    return Result;
}

TArray<UCUBEActionDefinition*> UCUBETool_DataQuery::GetAllActionDefinitions()
{
    TArray<UCUBEActionDefinition*> Result;
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    FARFilter Filter;
    Filter.ClassPaths.Add(UCUBEActionDefinition::StaticClass()->GetClassPathName());
    Filter.bRecursiveClasses = true;

    TArray<FAssetData> AssetList;
    AssetRegistryModule.Get().GetAssets(Filter, AssetList);
    AssetList.Sort([](const FAssetData& A, const FAssetData& B) { return A.AssetName.LexicalLess(B.AssetName); });

    for (const FAssetData& AssetData : AssetList)
    {
        if (UCUBEActionDefinition* Definition = Cast<UCUBEActionDefinition>(AssetData.GetAsset())) Result.Add(Definition);
    }
    return Result;
}

TArray<UCUBEBodyTypeDataAsset*> UCUBETool_DataQuery::GetAllBodyTypeDataAssets()
{
    TArray<UCUBEBodyTypeDataAsset*> Result;
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    FARFilter Filter;
    Filter.ClassPaths.Add(UCUBEBodyTypeDataAsset::StaticClass()->GetClassPathName());
    Filter.bRecursiveClasses = true;

    TArray<FAssetData> AssetList;
    AssetRegistryModule.Get().GetAssets(Filter, AssetList);
    AssetList.Sort([](const FAssetData& A, const FAssetData& B) { return A.AssetName.LexicalLess(B.AssetName); });

    for (const FAssetData& AssetData : AssetList)
    {
        if (UCUBEBodyTypeDataAsset* BodyTypeData = Cast<UCUBEBodyTypeDataAsset>(AssetData.GetAsset())) Result.Add(BodyTypeData);
    }
    return Result;
}

TArray<UCUBEEquipmentDataAsset*> UCUBETool_DataQuery::GetAllEquipmentDataAssets()
{
    TArray<UCUBEEquipmentDataAsset*> Result;
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    FARFilter Filter;
    Filter.ClassPaths.Add(UCUBEEquipmentDataAsset::StaticClass()->GetClassPathName());
    Filter.bRecursiveClasses = true;

    TArray<FAssetData> AssetList;
    AssetRegistryModule.Get().GetAssets(Filter, AssetList);
    AssetList.Sort([](const FAssetData& A, const FAssetData& B) { return A.AssetName.LexicalLess(B.AssetName); });

    for (const FAssetData& AssetData : AssetList)
    {
        if (UCUBEEquipmentDataAsset* WeaponData = Cast<UCUBEEquipmentDataAsset>(AssetData.GetAsset())) Result.Add(WeaponData);
    }
    return Result;
}