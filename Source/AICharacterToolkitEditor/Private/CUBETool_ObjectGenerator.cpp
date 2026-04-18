#include "CUBETool_ObjectGenerator.h"
#include "CUBEFEObjectData.h"
#include "CUBEActionDefinition.h"
#include "Engine/StaticMesh.h"
#include "AssetToolsModule.h"
#include "Factories/DataAssetFactory.h"
#include "Misc/MessageDialog.h"

void UCUBETool_ObjectGenerator::CreateFEODataAsset(
    FString ObjectName, FString MeshPath, float DetectionRadius,
    FGameplayTagQuery FilterQuery, const TArray<UCUBEActionDefinition*>& AffordanceActions)
{
    const FString FolderPath = TEXT("/Game/Data/DataAssets/Objects");
    const FString AssetName = FString::Printf(TEXT("DA_FEO_%s"), *ObjectName);
    const FString PackagePath = FolderPath / AssetName;

    if (FindPackage(nullptr, *PackagePath))
    {
        FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(TEXT("Error: Asset already exists!")));
        return;
    }

    IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();
    UDataAssetFactory* Factory = NewObject<UDataAssetFactory>();
    Factory->SupportedClass = UCUBEFEObjectData::StaticClass();

    UObject* NewAsset = AssetTools.CreateAsset(AssetName, FolderPath, UCUBEFEObjectData::StaticClass(), Factory);
    if (UCUBEFEObjectData* FEOData = Cast<UCUBEFEObjectData>(NewAsset))
    {
        FEOData->Mesh = LoadObject<UStaticMesh>(nullptr, *MeshPath);
        FEOData->DetectionRadius = DetectionRadius;
        FEOData->FilterQuery = FilterQuery;

        FEOData->AffordanceActions.Empty();
        for (UCUBEActionDefinition* Action : AffordanceActions)
        {
            if (Action) FEOData->AffordanceActions.Add(Action);
        }

        FEOData->MarkPackageDirty();
        FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(FString::Printf(TEXT("Success! Object Data '%s' created."), *ObjectName)));
    }
}