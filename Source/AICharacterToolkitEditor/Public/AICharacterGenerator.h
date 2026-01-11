#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Engine/DataAsset.h"
#include "Animation/AnimMontage.h"
#include "AICharacterGenerator.generated.h"

// --- 体格データアセット ---
UCLASS(BlueprintType)
class AICHARACTERTOOLKITEDITOR_API UAIBodyTypeDataAsset : public UPrimaryDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attachment")
        TMap<FString, FName> AttachmentMap;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Body")
        FVector MeshLocation = FVector(0.0f, 0.0f, -90.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Body")
        FRotator MeshRotation = FRotator(0.0f, 0.0f, -90.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Body")
        TSubclassOf<UAnimInstance> AnimBlueprintClass;
};

// --- 武器データアセット（ここを武器BP対応に修正） ---
UCLASS(BlueprintType)
class AICHARACTERTOOLKITEDITOR_API UAIWeaponDataAsset : public UPrimaryDataAsset
{
    GENERATED_BODY()
public:
    // 武器の実体となるBlueprintを指定
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
        TSubclassOf<AActor> WeaponClass;

    // 装備場所（AttachmentMapのキーに対応させる）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
        FString TargetBodyPart = TEXT("MainWeapon");

    // その武器専用の攻撃モーション
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
        UAnimMontage* AttackMontage;
};

// --- 設定構造体 ---
USTRUCT(BlueprintType)
struct FAICharacterParams
{
    GENERATED_BODY()

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
        USkeletalMesh* CharacterMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
        UAIBodyTypeDataAsset* BodyType;

    // WidgetのチェックボックスON/OFFを反映した「装備する武器」のリスト
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
        TArray<UAIWeaponDataAsset*> Weapons;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
        class UBehaviorTree* BehaviorTree;
};

UCLASS()
class AICHARACTERTOOLKITEDITOR_API UAICharacterGenerator : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, Category = "AI Tool")
        static void CreateCharacterBlueprint(FString AssetName, FAICharacterParams Settings);
};