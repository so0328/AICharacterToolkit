#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CUBECharacterData.generated.h"

class USkeletalMesh;
class UBehaviorTree;
class UCUBEBodyTypeDataAsset;
class UCUBEEquipmentDataAsset;
class UCUBEActionDefinition;

// --- 規範リスト定義 ---

UENUM(BlueprintType)
enum class ECUBENormType : uint8
{
    Norm01 UMETA(DisplayName = "規範01（ここに意味を書く）"),
    Norm02 UMETA(DisplayName = "規範02（ここに意味を書く）"),
    Norm03 UMETA(DisplayName = "規範03（ここに意味を書く）"),
    Norm04 UMETA(DisplayName = "規範04（ここに意味を書く）"),
    Norm05 UMETA(DisplayName = "規範05（ここに意味を書く）")
};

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
        TObjectPtr<UCUBEEquipmentDataAsset> DefaultEquipment;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Data|Action")
        TArray<TObjectPtr<UCUBEActionDefinition>> InnateActions;

    // --- 性格パラメータ ---

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Personality")
        int32 Proactive;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Personality")
        int32 Conservative;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Personality")
        int32 Rational;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Personality")
        int32 Coorperative;

    // --- 規範（仮実装） ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Norms")
        TSet<ECUBENormType> ActiveNorms;
};