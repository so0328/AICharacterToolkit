#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Engine/DataAsset.h"
#include "Animation/AnimMontage.h"
#include "AICharacterGenerator.generated.h"

//前方宣言（コンパイル時間を短縮し、依存関係を整理）
class ACharacter;
class UAnimInstance;
class UBehaviorTree;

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

// --- 武器データアセット ---
UCLASS(BlueprintType)
class AICHARACTERTOOLKITEDITOR_API UAIWeaponDataAsset : public UPrimaryDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
        TSubclassOf<AActor> WeaponClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
        FString TargetBodyPart = TEXT("MainWeapon");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
        UAnimMontage* AttackMontage;
};

// --- 設定構造体 ---
USTRUCT(BlueprintType)
struct FAICharacterParams
{
    GENERATED_BODY()

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
        USkeletalMesh* CharacterMesh = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
        UAIBodyTypeDataAsset* BodyType = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
        TArray<UAIWeaponDataAsset*> Weapons;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
        UBehaviorTree* BehaviorTree = nullptr;
};

UCLASS()
class AICHARACTERTOOLKITEDITOR_API UAICharacterGenerator : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    /** メインの作成関数 */
    UFUNCTION(BlueprintCallable, Category = "AI Tool")
        static void CreateCharacterBlueprint(const FString& AssetName, const FAICharacterParams& Settings);

private:
    /** パッケージとBPアセットを作成する */
    static UBlueprint* CreateBlueprintAsset(const FString& AssetName, const FString& FolderPath);

    /** 生成されたBPの初期値（CDO）を設定する */
    static void ConfigureCharacterCDO(UBlueprint* NewBP, const FAICharacterParams& Settings);

    /** 変更を確定して保存する */
    static void SaveBlueprintAsset(UBlueprint* NewBP);
};