#include "AICharacterGenerator.h"
#include "AssetToolsModule.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "FileHelpers.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AIController.h"
#include "GameFramework/Character.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/ChildActorComponent.h" // これが必要
#include "BehaviorTree/BehaviorTree.h"
#include "Engine/SimpleConstructionScript.h"
#include "Engine/SCS_Node.h"

void UAICharacterGenerator::CreateCharacterBlueprint(FString AssetName, FAICharacterParams Settings)
{
    if (AssetName.IsEmpty()) return;

    FString PackagePath = TEXT("/Game/CreatedCharacters/");
    FString FullPath = PackagePath + AssetName;

    if (StaticFindObject(UObject::StaticClass(), nullptr, *FullPath)) return;

    UPackage* Package = CreatePackage(*FullPath);
    UBlueprint* NewBP = FKismetEditorUtilities::CreateBlueprint(
        ACharacter::StaticClass(), Package, *AssetName, BPTYPE_Normal,
        UBlueprint::StaticClass(), UBlueprintGeneratedClass::StaticClass()
    );

    if (NewBP)
    {
        ACharacter* CDO = Cast<ACharacter>(NewBP->GeneratedClass->GetDefaultObject());
        if (CDO)
        {
            // --- 1. ビジュアルと向きの設定 ---
            if (CDO->GetMesh())
            {
                if (Settings.CharacterMesh) CDO->GetMesh()->SetSkeletalMesh(Settings.CharacterMesh);
                CDO->GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
                CDO->GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
                if (Settings.BodyType) CDO->GetMesh()->SetAnimInstanceClass(Settings.BodyType->AnimBlueprintClass);
            }

            // --- 2. 武器装備 ---
            /*
            for (UAIWeaponDataAsset* WeaponData : Settings.Weapons)
            {
                if (WeaponData)
                {
                    UE_LOG(LogTemp, Warning, TEXT("Processing Weapon: %s"), *WeaponData->GetName());
                }
                else
                {
                    UE_LOG(LogTemp, Error, TEXT("WeaponData is NULL!"));
                }

                // 有効なデータがあり、かつWeaponClassが指定されている場合のみ生成
                if (!WeaponData || !WeaponData->WeaponClass) continue;

                UChildActorComponent* WeaponComp = NewObject<UChildActorComponent>(
                    NewBP,
                    MakeUniqueObjectName(NewBP, UChildActorComponent::StaticClass(), TEXT("WeaponComp")),
                    RF_ArchetypeObject | RF_Public
                    );

                // 武器BPをセット
                WeaponComp->SetChildActorClass(WeaponData->WeaponClass);

                // アタッチ
                FName TargetSocket = TEXT("hand_rSocket");
                if (Settings.BodyType && Settings.BodyType->AttachmentMap.Contains(WeaponData->TargetBodyPart))
                {
                    TargetSocket = Settings.BodyType->AttachmentMap[WeaponData->TargetBodyPart];
                }

                WeaponComp->SetupAttachment(CDO->GetMesh(), TargetSocket);
                NewBP->ComponentTemplates.Add(WeaponComp);
            }*/
            // --- DEBUG: SCSを使って「空の」StaticMeshComponentを設計図に登録する ---
            UE_LOG(LogTemp, Warning, TEXT("=== DEBUG: SCS Add Component Start ==="));

            if (USimpleConstructionScript* SCS = NewBP->SimpleConstructionScript)
            {
                // 1. SCSノードを作成（StaticMeshComponent用）
                // 名前を "DebugCube" に固定します
                USCS_Node* CubeNode = SCS->CreateNode(UStaticMeshComponent::StaticClass(), TEXT("DebugCube"));

                if (CubeNode)
                {
                    // 2. 親(Mesh)を指定してアタッチ
                    // ACharacterの標準メッシュ名は "CharacterMesh0" です
                    CubeNode->ParentComponentOrVariableName = TEXT("CharacterMesh0");

                    // 3. SCSツリーに追加
                    SCS->AddNode(CubeNode);

                    UE_LOG(LogTemp, Warning, TEXT("Successfully added DebugCube node to SCS Tree."));
                }
            }
            else
            {
                UE_LOG(LogTemp, Error, TEXT("SCS is NULL! Check if NewBP is valid."));
            }

            // 最後にコンパイルと保存を走らせる
            FKismetEditorUtilities::CompileBlueprint(NewBP);
            NewBP->MarkPackageDirty();

            UE_LOG(LogTemp, Warning, TEXT("=== DEBUG: SCS Add Component End ==="));

            // --- 3. AI設定 ---
            CDO->AIControllerClass = AAIController::StaticClass();
            CDO->AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
        }


        TArray<UPackage*> ToSave;
        ToSave.Add(Package);
        FEditorFileUtils::PromptForCheckoutAndSave(ToSave, false, false);
        FAssetRegistryModule::AssetCreated(NewBP);
    }
}