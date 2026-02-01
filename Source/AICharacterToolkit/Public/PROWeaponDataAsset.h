// PROWeaponDataAsset.h
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h" // タグを使うために必須
#include "PROWeaponDataAsset.generated.h"

/**
 * 武器定義データ
 * UI表示用の情報と、実際にスポーンするActor、そしてAIへの認識タグを持つ
 */
UCLASS(BlueprintType)
class AICHARACTERTOOLKIT_API UPROWeaponDataAsset : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    // --- UI表示用 ---
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
        FText DisplayName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
        UTexture2D* Icon;

    // --- 実体（Visual & Physics） ---
    // 実際にスポーンさせる武器のBlueprintクラス（BP_WeaponBaseなど）
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
        TSubclassOf<AActor> WeaponActorClass;

    // どのソケットにつけるか（例: "Socket_Weapon_R"）
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
        FName AttachSocketName = FName("Socket_Weapon_R");

    // 位置・回転の微調整用
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
        FTransform RelativeTransform;

    // --- 脳（AI）への通知用 ---
    // これを持った時、AIに付与されるタグ（例: Item.Weapon.Sword, Trait.Sharp）
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tags")
        FGameplayTagContainer OwnedTags;
};