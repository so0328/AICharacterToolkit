#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "CUBEActionDefinition.generated.h"

class UAnimMontage;
class UBehaviorTree;
class UTexture2D;
class UCUBEActionDefinition;

/*
*   アクションの提供元
*   破棄条件や状態異常時のフィルタリングに使用する
*/
UENUM(BlueprintType)
enum class ECUBEActionSource : uint8
{
    Innate      UMETA(DisplayName = "Innate"),      // 基本アクション
    Equipment   UMETA(DisplayName = "Equipment"),   // 装備アクション
    FactEmitter UMETA(DisplayName = "Fact Emitter") // 環境アクション
};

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
*   キャラクターが保持する動的コンテキスト
*/
USTRUCT(BlueprintType)
struct FCUBEActionContext
{
    GENERATED_BODY()

    // アクションの定義への参照
    UPROPERTY(BlueprintReadWrite, Category = "CUBE|ActionContext")
        TObjectPtr<const UCUBEActionDefinition> Definition = nullptr;

    // 実行者
    UPROPERTY(BlueprintReadWrite, Category = "CUBE|ActionContext")
        TObjectPtr<AActor> OwnerActor = nullptr;

    // 対象者
    UPROPERTY(BlueprintReadWrite, Category = "CUBE|ActionContext")
        TObjectPtr<AActor> TargetActor = nullptr;

    // 目的地
    UPROPERTY(BlueprintReadWrite, Category = "CUBE|ActionContext")
        FVector TargetLocation = FVector(MAX_flt, MAX_flt, MAX_flt);

    bool HasValidLocation() const
    {
        // X座標がMAX_fltでなければ、何かしらの有効な座標がセットされたと判断する
        return TargetLocation.X != MAX_flt;
    }

    // アクションの出所
    UPROPERTY(BlueprintReadWrite, Category = "CUBE|ActionContext")
        ECUBEActionSource SourceType = ECUBEActionSource::Innate;

    // 最後に実行した時間（クールダウン計算用）
    UPROPERTY(BlueprintReadWrite, Category = "CUBE|ActionContext")
        float LastUsedTime = -1.0f;

    // FEアクションの有効時間（0.0は無期限）
    UPROPERTY(BlueprintReadWrite, Category = "CUBE|ActionContext")
        float ExpirationTime = 0.0f;

    // 構造体の比較用（手持ちのアクション内の重複チェック）
    bool operator==(const FCUBEActionContext& Other) const
    {
        // 設計図と出所が同じなら，同じアクションとして扱う
        return Definition == Other.Definition && SourceType == Other.SourceType;
    }
};

/*
 * アクション定義の最小単位 (Data Asset)
 */
UCLASS(Blueprintable, BlueprintType)
class AICHARACTERTOOLKIT_API UCUBEActionDefinition : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    UCUBEActionDefinition();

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
        float BaseScore;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Scoring|Stimulus")
        TMap<FGameplayTag, float> StimulusScoreBonuses;

    // 各性格によるスコア補正の影響度
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Scoring|Personality")
        float ProactiveWeight = 0.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Scoring|Personality")
        float ConservativeWeight = 0.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Scoring|Personality")
        float RationalWeight = 0.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Scoring|Personality")
        float CoorperativeWeight = 0.0f;

    // 有効射程 (cm)
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Scoring")
        float MaxRange;

    // 再使用待機時間 (秒)
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Scoring")
        float CooldownTime;

    // --- Execution Conditions（実行の前提条件） ---

    // ①キャラクターの状態に対する条件
    // 参照先：ActionManager -> ActiveTags
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Condition")
        FGameplayTagQuery SelfTagCondition;

    // ②キャラクターの記憶に対する条件
    // 参照先：AIController -> ActiveMemories
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Condition")
        FGameplayTagQuery MemoryTagCondition;

    // --- Execution（実行時データ） ---

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Execution")
        TObjectPtr<UBehaviorTree> ActionBehavior;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Execution")
        TObjectPtr<UAnimMontage> MontageToPlay;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Action|Execution")
        ECUBEMovementPolicy MovementPolicy;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Action|Effect")
        FGameplayTag HitEffectTag;

public:
    // =========================================================================
    // Core BT Interface
    // =========================================================================

    // --- 思考 (Brain) ---
    virtual float CalculateScore(const FCUBEActionContext& Context) const;

    // --- 実行 (Body) ---
    virtual void OnActivate(const FCUBEActionContext& Context) const;
    virtual void OnTick(const FCUBEActionContext& Context, float DeltaTime) const;
    virtual void OnDeactivate(const FCUBEActionContext& Context) const;
};