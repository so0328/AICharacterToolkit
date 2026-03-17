#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CUBECharacterData.generated.h"

class USkeletalMesh;
class UBehaviorTree;
class UCUBEBodyTypeDataAsset;
class UCUBEWeaponDataAsset;
class UCUBEActionCard;

/*
 * キャラクターの個性を定義するコア・データアセット
 * エディタUIで設定された各種パラメータを保持し、CUBECharacter に注入される
 */
UCLASS(BlueprintType)
class AICHARACTERTOOLKIT_API UCUBECharacterData : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    // --- 基本情報 ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Data|Basic")
        FString CharacterDisplayName;

    // --- 外見・アニメーション ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Data|Visual")
        TObjectPtr<USkeletalMesh> CharacterMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Data|Visual")
        TObjectPtr<UCUBEBodyTypeDataAsset> BodyType;

    // --- AI・ロジック ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Data|AI")
        TObjectPtr<UBehaviorTree> AIBehavior;

    // --- 装備・アクション ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Data|Equipment")
        TObjectPtr<UCUBEWeaponDataAsset> DefaultWeapon;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Data|Action")
        TArray<TObjectPtr<UCUBEActionCard>> ActionDeck;
};