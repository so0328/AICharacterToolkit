#include "AICharacterToolLibrary.h"

#include "PROCharacter.h"
#include "PROAIController.h"
#include "AIBodyTypeDataAsset.h"
#include "PROWeaponDataAsset.h"
#include "ActionCard.h"
#include "AssetRegistry/AssetRegistryModule.h"

// Engine Functions
#include "AssetToolsModule.h"
#include "Factories/BlueprintFactory.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Engine/SkeletalMesh.h"
#include "Components/SkeletalMeshComponent.h"
#include "Misc/MessageDialog.h"
#include "BehaviorTree/BehaviorTree.h"
#include "GameFramework/CharacterMovementComponent.h"

// ---------------------------------------------------------
// メイン処理
// ---------------------------------------------------------
void UAICharacterToolLibrary::CreateAICharacter(
    FString CharacterName, 
    FString MeshPath, 
    FString BodyType, 
    FString BTPath, 
    UPROWeaponDataAsset* WeaponData,
    const TArray<UActionCard*>& ActionCards
)
{
    // 保存先の定義
    const FString FolderPath = TEXT("/Game/CreatedCharacters");
    const FString AssetName = FString::Printf(TEXT("BP_%s"), *CharacterName);

    // BPアセット生成（親クラスは APROCharacter !）
    UBlueprint* NewBP = CreateBlueprintAsset(FolderPath, AssetName, APROCharacter::StaticClass());
    if (!NewBP)
    {
        // エラーは内部でログ出力済み
        return;
    }

    // メッシュ適用
    ApplyMeshToCharacter(NewBP, MeshPath);

    // 体格データ適用
    ApplyBodyTypeToCharacter(NewBP, BodyType);

    // AIロジック適用（PROAIController と AIBehavior を設定）
    ApplyAILogicToCharacter(NewBP, BTPath);

    // 装備適用
    ApplyWeaponToCharacter(NewBP, WeaponData);

    // アクション適用
    ApplyActionCardsToCharacter(NewBP, ActionCards);

    // 保存とコンパイル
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

void UAICharacterToolLibrary::ApplyBodyTypeToCharacter(UBlueprint* TargetBP, FString BodyType)
{
    if (!TargetBP || BodyType.IsEmpty()) return;

    // 1. パスの構築
    // UIで "Male" が選ばれたら -> "/Game/Data/BodyTypes/DA_Male" を探しに行く
    FString AssetPath = FString::Printf(TEXT("/Game/Data/BodyTypes/DA_%s"), *BodyType);

    // 2. ロード
    UAIBodyTypeDataAsset* BodyData = LoadObject<UAIBodyTypeDataAsset>(nullptr, *AssetPath);
    if (!BodyData)
    {
        UE_LOG(LogTemp, Warning, TEXT("BodyType DataAsset Not Found: %s"), *AssetPath);
        return;
    }

    // 3. 適用 (CDO編集)
    APROCharacter* CDO = Cast<APROCharacter>(TargetBP->GeneratedClass->GetDefaultObject());
    if (CDO)
    {
        USkeletalMeshComponent* Mesh = CDO->GetMesh();

        // アニメーション設定
        if (BodyData->AnimBlueprintClass)
        {
            Mesh->SetAnimInstanceClass(BodyData->AnimBlueprintClass);
        }

        // 位置調整
        Mesh->SetRelativeLocation(BodyData->MeshLocation);
        Mesh->SetRelativeRotation(BodyData->MeshRotation);
    }

    TargetBP->Modify();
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

    if (UCharacterMovementComponent* MoveComp = CDO->GetCharacterMovement())
    {
        // "Use Acceleration For Paths" をONにする
        if (FProperty* Prop = MoveComp->GetClass()->FindPropertyByName(TEXT("bUseAccelerationForPaths")))
        {
            if (FBoolProperty* BoolProp = CastField<FBoolProperty>(Prop))
            {
                BoolProp->SetPropertyValue_InContainer(MoveComp, true);
            }
        }
    }

    TargetBP->Modify();
}

void UAICharacterToolLibrary::ApplyWeaponToCharacter(UBlueprint* TargetBP, UPROWeaponDataAsset* WeaponData)
{
    // 武器が選択されていない(None)場合は何もしない
    if (!TargetBP || !WeaponData) return;

    // CDOを取得して書き込む
    APROCharacter* CDO = Cast<APROCharacter>(TargetBP->GeneratedClass->GetDefaultObject());
    if (CDO)
    {
        // PROCharacter.h で定義されている変数 "DefaultWeapon" にセット
        CDO->DefaultWeapon = WeaponData;

        // 変更を通知
        TargetBP->Modify();
        CDO->MarkPackageDirty();
    }
}

TArray<UActionCard*> UAICharacterToolLibrary::GetAllActionCards()
{
    TArray<UActionCard*> Result;

    // AssetRegistryモジュールの取得
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");

    // フィルタ設定: UActionCardクラスを検索
    FARFilter Filter;
    Filter.ClassPaths.Add(UActionCard::StaticClass()->GetClassPathName());
    Filter.bRecursiveClasses = true; // 子クラスも含む

    TArray<FAssetData> AssetList;
    AssetRegistryModule.Get().GetAssets(Filter, AssetList);

    // ロードして配列に追加
    for (const FAssetData& AssetData : AssetList)
    {
        if (UActionCard* Card = Cast<UActionCard>(AssetData.GetAsset()))
        {
            Result.Add(Card);
        }
    }

    return Result;
}

// --- BPにアクションカードを書き込む ---
void UAICharacterToolLibrary::ApplyActionCardsToCharacter(UBlueprint* TargetBP, const TArray<UActionCard*>& ActionCards)
{
    if (!TargetBP || !TargetBP->GeneratedClass) return;

    // CDO (Class Default Object) を取得して、初期値を書き換える
    APROCharacter* CDO = Cast<APROCharacter>(TargetBP->GeneratedClass->GetDefaultObject());
    if (CDO)
    {
        // プロパティにセット
        CDO->ActionDeck = ActionCards;

        // 変更を通知 (エディタに保存させるため)
        TargetBP->MarkPackageDirty();
    }
}