#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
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
    Norm02 UMETA(DisplayName = "規範02：単一動作継続の回避"),
    Norm03 UMETA(DisplayName = "規範03（ここに意味を書く）"),
    Norm04 UMETA(DisplayName = "規範04（ここに意味を書く）"),
    Norm05 UMETA(DisplayName = "規範05：空間情報の知覚と適応"),
    Norm06 UMETA(DisplayName = "規範06（ここに意味を書く）"),
    Norm07 UMETA(DisplayName = "規範07（外部刺激への反応）")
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
    /* * ---------------------------------------------------------
     * 基本情報
     * ---------------------------------------------------------
     */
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

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Data|Will")
        TArray < TObjectPtr<class UCUBEPurposeBase>> InitialPurposes;

    // --- 能力・性質タグ（生まれ持った不変の性質）---

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Data|Tags")
        FGameplayTagContainer BasicTags;

    // --- 装備・アクション ---

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Data|Equipment")
        TObjectPtr<UCUBEEquipmentDataAsset> DefaultEquipment;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Data|Action")
        TArray<TObjectPtr<UCUBEActionDefinition>> InnateActions;

    // --- 目的(Will)パラメータ ---

    // 全てのアクションがこの値を下回ったときに「暇」と判定しWillから目的を提供
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Data|Will")
        float IdleScoreThreshold = 30.0f;

    /* * ---------------------------------------------------------
     * 性格・規範
     * ---------------------------------------------------------
     */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Personality")
        int32 Proactive;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Personality")
        int32 Conservative;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Personality")
        int32 Rational;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Personality")
        int32 Coorperative;

    // --- 規範 ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Norms")
        TSet<ECUBENormType> ActiveNorms;

    // --- 規範用パラメータ ---

    // -- 記憶・学習 --
    
    // 1回実行するごとにスコアから減算される飽きによる補正
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Norms|AvoidMonotony")
        float BoredomPenaltyValue = 20.0f;

    // 他の行動をとった際に回復する量
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Norms|AvoidMonotony")
        float BoredomRecoveryValue = 10.0f;

    /* * ---------------------------------------------------------
     * 知覚パラメータ
     * ---------------------------------------------------------
     */

    // --- 視覚パラメータ ---

    // 視界の最大半径
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Perception|Visual")
        float VisionRadius = 1500.0f;

    // 周辺視野の半径（この距離であれば背後でも気付く範囲）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Perception|Visual")
        float PeripheralRadius = 300.0f;

    // 視野角の半分（例：60.0f なら前方120度の視界）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Perception|Visual")
        float VisionHalfAngle = 60.0f;

    // --- 意味翻訳辞書 ---

    //   Key: 物理的な対象のタグ
    // Value: 自分にとっての意味タグ
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Perception|Translation")
        TMap<FGameplayTag, FGameplayTag> PerceptionMap;
};