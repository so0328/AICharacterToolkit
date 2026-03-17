#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "CUBEActionCard.generated.h"

class UAnimMontage;
class UBehaviorTree;
class UTexture2D;

/*
 * アクション実行時の移動制御タイプ
 */
UENUM(BlueprintType)
enum class ECUBEMovementPolicy : uint8
{
    None            UMETA(DisplayName = "None"),
    MoveToTarget    UMETA(DisplayName = "Move To Target"),
    KeepDist        UMETA(DisplayName = "Keep Distance")
};

/*
 * 汎用ビヘイビアツリーがスコア（優先度）を計算するための状況コンテキスト
 */
USTRUCT(BlueprintType)
struct FCUBEScoreContext
{
    GENERATED_BODY()

        UPROPERTY(BlueprintReadWrite, Category = "CUBE|Context")
        float DistanceToTarget = 0.0f;

    UPROPERTY(BlueprintReadWrite, Category = "CUBE|Context")
        TObjectPtr<AActor> OwnerActor = nullptr;

    UPROPERTY(BlueprintReadWrite, Category = "CUBE|Context")
        TObjectPtr<AActor> TargetActor = nullptr;
};

/*
 * C.U.B.E. アクション定義の最小単位 (Data Asset)
 */
UCLASS(Blueprintable, BlueprintType)
class AICHARACTERTOOLKIT_API UCUBEActionCard : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    UCUBEActionCard();

    // --- Identity（識別情報） ---

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Identity")
        FName ActionName;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Identity")
        FGameplayTagContainer IdentityTags;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CUBE|Action|Identity")
        TObjectPtr<UTexture2D> Icon;

    // --- Scoring（スコア計算用パラメータ） ---

    // 基礎優先度 (0.0 - 100.0)
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Scoring", meta = (ClampMin = "0.0", ClampMax = "100.0", UIMin = "0.0", UIMax = "100.0"))
        float BaseScorePercent;

    // 有効射程 (cm)
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Scoring")
        float MaxRange;

    // 再使用待機時間 (秒)
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Scoring")
        float CooldownTime;

    // --- Execution（実行時データ） ---

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Execution")
        TObjectPtr<UBehaviorTree> ActionBehavior;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Execution")
        TObjectPtr<UAnimMontage> MontageToPlay;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Execution")
        ECUBEMovementPolicy MovementPolicy;

public:
    // =========================================================================
    // Core BT Interface
    // =========================================================================

    // --- 思考 (Brain) ---
    virtual float CalculateScore(const FCUBEScoreContext& Context) const;

    // --- 実行 (Body) ---
    virtual void OnActivate(AActor* Owner, AActor* Target) const;
    virtual void OnTick(AActor* Owner, float DeltaTime) const;
    virtual void OnDeactivate(AActor* Owner) const;

protected:
    // 内部計算用に0.0〜1.0に正規化された基礎スコアを返す
    virtual float GetNormalizedBaseScore() const;
};