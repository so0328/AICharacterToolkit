#include "AICharacterToolLibrary.h"

#include "PROCharacter.h"
#include "PROAIController.h"

// Engine Functions
#include "AssetToolsModule.h"
#include "Factories/BlueprintFactory.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Engine/SkeletalMesh.h"
#include "Components/SkeletalMeshComponent.h"
#include "Misc/MessageDialog.h"
#include "BehaviorTree/BehaviorTree.h"

// ---------------------------------------------------------
// メイン処理
// ---------------------------------------------------------
void UAICharacterToolLibrary::CreateAICharacter(FString CharacterName, FString MeshPath, FString BodyType, FString BTPath)
{
    // 1. 保存先の定義
    const FString FolderPath = TEXT("/Game/CreatedCharacters");
    const FString AssetName = FString::Printf(TEXT("BP_%s"), *CharacterName);

    // 2. BPアセット生成（親クラスは APROCharacter !）
    UBlueprint* NewBP = CreateBlueprintAsset(FolderPath, AssetName, APROCharacter::StaticClass());
    if (!NewBP)
    {
        // エラーは内部でログ出力済み
        return;
    }

    // 3. メッシュ適用
    ApplyMeshToCharacter(NewBP, MeshPath);

    // 4. AIロジック適用（PROAIController と AIBehavior を設定）
    ApplyAILogicToCharacter(NewBP, BTPath);

    // 5. 保存とコンパイル
    FKismetEditorUtilities::CompileBlueprint(NewBP);

    // 完了通知
    FString Msg = FString::Printf(TEXT("Success! PROCharacter '%s' created."), *CharacterName);
    FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(Msg));
}

// ---------------------------------------------------------
// ヘルパー関数群
// ---------------------------------------------------------

UBlueprint* UAICharacterToolLibrary::CreateBlueprintAsset(FString SavePath, FString AssetName, UClass* ParentClass)
{
    FString PackagePath = SavePath / AssetName;

    // 重複チェック
    if (FindPackage(nullptr, *PackagePath))
    {
        FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(TEXT("Error: Asset already exists!")));
        return nullptr;
    }

    // ファクトリー設定
    IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();
    UBlueprintFactory* Factory = NewObject<UBlueprintFactory>();
    Factory->ParentClass = ParentClass; // ここに APROCharacter が入る

    // 生成実行
    UObject* NewAsset = AssetTools.CreateAsset(AssetName, SavePath, UBlueprint::StaticClass(), Factory);
    return Cast<UBlueprint>(NewAsset);
}

void UAICharacterToolLibrary::ApplyMeshToCharacter(UBlueprint* TargetBP, FString MeshPath)
{
    if (!TargetBP) return;

    USkeletalMesh* SelectedMesh = LoadObject<USkeletalMesh>(nullptr, *MeshPath);
    if (!SelectedMesh) return;

    // CDO (Class Default Object) を APROCharacter として取得
    APROCharacter* CDO = Cast<APROCharacter>(TargetBP->GeneratedClass->GetDefaultObject());
    if (CDO)
    {
        CDO->GetMesh()->SetSkeletalMesh(SelectedMesh);

        // 位置・回転の補正 (PROCharacter標準の向きに合わせる)
        CDO->GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -90.0f));
        CDO->GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));

        TargetBP->Modify();
    }
}

void UAICharacterToolLibrary::ApplyAILogicToCharacter(UBlueprint* TargetBP, FString BTPath)
{
    if (!TargetBP) return;

    // ここが重要！ APROCharacter にキャストすることで、独自の変数を扱えるようにする
    APROCharacter* CDO = Cast<APROCharacter>(TargetBP->GeneratedClass->GetDefaultObject());
    if (!CDO) return;

    // --- 1. コントローラーの設定 (PROAIController) ---
    CDO->AIControllerClass = APROAIController::StaticClass();
    CDO->AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

    // --- 2. Behavior Treeの設定 ---
    if (!BTPath.IsEmpty())
    {
        UBehaviorTree* SelectedBT = LoadObject<UBehaviorTree>(nullptr, *BTPath);
        if (SelectedBT)
        {
            // PROCharacter.h で定義された "AIBehavior" 変数に直接セット！
            // これで安全確実につながります。
            CDO->AIBehavior = SelectedBT;
        }
    }

    TargetBP->Modify();
}