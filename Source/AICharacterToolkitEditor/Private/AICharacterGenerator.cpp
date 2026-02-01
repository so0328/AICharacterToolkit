/*
#include "AICharacterGenerator.h"
#include "PROCharacter.h"
#include "PROAIController.h"

// Unreal Ed / Asset Modules
#include "AssetToolsModule.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "FileHelpers.h"
#include "AssetRegistry/AssetRegistryModule.h"

// Game Classes
#include "AIController.h"
#include "GameFramework/Character.h"
#include "Components/SkeletalMeshComponent.h"
#include "BehaviorTree/BehaviorTree.h"*/
/*

void UAICharacterGenerator::CreateCharacterBlueprint(const FString& AssetName, const FAICharacterParams& Settings)
{
    // 1. バリデーション
    if (AssetName.IsEmpty())
    {
        UE_LOG(LogTemp, Error, TEXT("AICharacterGenerator: Asset Name is empty!"));
        return;
    }

    // 2. アセットファイルの作成
    UBlueprint* NewBP = CreateBlueprintAsset(AssetName, TEXT("/Game/CreatedCharacters/"));
    if (!NewBP)
    {
        UE_LOG(LogTemp, Error, TEXT("AICharacterGenerator: Failed to create Blueprint asset."));
        return;
    }

    // 3. プロパティ（CDO）の設定
    ConfigureCharacterCDO(NewBP, Settings);

    // 4. 保存
    SaveBlueprintAsset(NewBP);
}

UBlueprint* UAICharacterGenerator::CreateBlueprintAsset(const FString& AssetName, const FString& FolderPath)
{
    FString FullPath = FolderPath + AssetName;

    // 同名アセットの存在確認
    if (StaticFindObject(UObject::StaticClass(), nullptr, *FullPath))
    {
        UE_LOG(LogTemp, Warning, TEXT("Asset already exists at %s"), *FullPath);
        return nullptr;
    }

    UPackage* Package = CreatePackage(*FullPath);

    // Characterクラスを親としてBPを作成
    UBlueprint* NewBP = FKismetEditorUtilities::CreateBlueprint(
        APROCharacter::StaticClass(),
        Package,
        *AssetName,
        BPTYPE_Normal,
        UBlueprint::StaticClass(),
        UBlueprintGeneratedClass::StaticClass()
    );

    return NewBP;
}

void UAICharacterGenerator::ConfigureCharacterCDO(UBlueprint* NewBP, const FAICharacterParams& Settings)
{
    if (!NewBP || !NewBP->GeneratedClass) return;

    APROCharacter* CDO = Cast<APROCharacter>(NewBP->GeneratedClass->GetDefaultObject());
    if (!CDO) return;

    // --- メッシュ設定 ---
    if (USkeletalMeshComponent* MeshComp = CDO->GetMesh())
    {
        if (Settings.CharacterMesh)
        {
            MeshComp->SetSkeletalMesh(Settings.CharacterMesh);
        }

        // 体格データがあれば位置調整とAnimBPを適用
        if (Settings.BodyType)
        {
            MeshComp->SetRelativeLocation(Settings.BodyType->MeshLocation);
            MeshComp->SetRelativeRotation(Settings.BodyType->MeshRotation);
            MeshComp->SetAnimInstanceClass(Settings.BodyType->AnimBlueprintClass);
        }
        else
        {
            // デフォルトの向き
            MeshComp->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
            MeshComp->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
        }
    }

    // --- AI設定 ---
    UE_LOG(LogTemp, Warning, TEXT("Before: AIBehavior = %s"), *GetNameSafe(CDO->AIBehavior));
    CDO->AIControllerClass = APROAIController::StaticClass();
    CDO->AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

    CDO->AIBehavior = Settings.BehaviorTree;
    UE_LOG(LogTemp, Warning, TEXT("After: AIBehavior = %s"), *GetNameSafe(CDO->AIBehavior));
}

void UAICharacterGenerator::SaveBlueprintAsset(UBlueprint* NewBP)
{
    if (!NewBP) return;

    // アセットの更新を通知
    FAssetRegistryModule::AssetCreated(NewBP);
    NewBP->Modify();

    FKismetEditorUtilities::CompileBlueprint(NewBP);

    // 保存ダイアログを出さずに強制保存したい場合はこちら（今回は安全のためプロンプトあり）
    TArray<UPackage*> ToSave;
    ToSave.Add(NewBP->GetOutermost());

    // false, false = 保存確認ダイアログを出さずに保存する場合は引数を調整してください
    FEditorFileUtils::PromptForCheckoutAndSave(ToSave, false, false);

    UE_LOG(LogTemp, Log, TEXT("AI Character Created Successfully: %s"), *NewBP->GetName());
}*/