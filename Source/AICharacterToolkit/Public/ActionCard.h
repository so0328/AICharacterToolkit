#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "ActionCard.generated.h"

class UAnimMontage;
class UBehaviorTree;

/**
 * アクション実行時の移動タイプ
 */
UENUM(BlueprintType)
enum class EMovementPolicy : uint8
{
    None            UMETA(DisplayName = "None"),
    MoveToTarget    UMETA(DisplayName = "Move To Target"), // 対象に向かって移動
    KeepDist        UMETA(DisplayName = "Keep Distance")   // 距離を維持（引き撃ち等）
};

/**
 * スコア計算に必要な状況コンテキスト
 * 距離、ターゲット情報など、計算に必要な外部情報をまとめたもの
 */
USTRUCT(BlueprintType)
struct FScoreContext
{
    GENERATED_BODY()

        UPROPERTY(BlueprintReadWrite)
        float DistanceToTarget = 0.0f;

    UPROPERTY(BlueprintReadWrite)
        TObjectPtr<AActor> OwnerActor = nullptr;

    UPROPERTY(BlueprintReadWrite)
        TObjectPtr<AActor> TargetActor = nullptr;

    // 必要に応じて拡張（例: 自身のHP、弾数など）
};

/**
 * C.U.B.E. Action Card Base Class
 * Core BTが思考（計算）と実行を行うための戦略データの最小単位
 */
UCLASS(Blueprintable, BlueprintType)
class AICHARACTERTOOLKIT_API UActionCard : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    UActionCard();

    // =========================================================================
    // Properties (Data Asset Settings)
    // =========================================================================

    // --- Identity ---

    /** デバッグや識別用の名前 */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Action|Identity")
        FName ActionName;

    /** フィルタリングや状況判定用のタグ (例: Action.Attack, State.Emergency) */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Action|Identity")
        FGameplayTagContainer IdentityTags;

    //** アクション識別用のアイコン*/
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Action|Identity")
        class UTexture2D* Icon = nullptr;

    // --- Scoring ---

    /** 基礎スコア (0.0 - 1.0) - 条件を満たした場合のデフォルトの優先度 */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Action|Scoring")
        float BaseScore;

    /** 有効射程 (cm) - この距離以内でないと候補に上がらない、またはスコアが下がる */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Action|Scoring")
        float MaxRange;

    /** 再使用待機時間 (秒) - ※Runtimeの状態管理はController側で行う */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Action|Scoring")
        float CooldownTime;

    // --- Execution ---
    /** 実行するBT*/
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Action|Execution")
        TObjectPtr<class UBehaviorTree> ActionBehavior;

    /** 実行時に再生するモーション */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Action|Execution")
        TObjectPtr<UAnimMontage> MontageToPlay;

    /** アクション中の移動制御タイプ */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Action|Execution")
        EMovementPolicy MovementPolicy;


    // =========================================================================
    // Methods (Logic)
    // Core BTから呼ばれるインターフェース。const関数として定義し、副作用を持たせない。
    // =========================================================================

public:
    /**
     * [脳] スコア計算
     * Context情報を元に、このアクションの現在の優先度(0.0-1.0)を返す。
     */
    virtual float CalculateScore(const FScoreContext& Context) const;

    /**
     * [体] 実行開始時
     * アクション開始時の初期化処理（武器の構え、弾のスポーン、当たり判定ONなど）
     */
    virtual void OnActivate(AActor* Owner, AActor* Target) const;

    /**
     * [体] 実行中 (Tick)
     * アクション実行中の継続処理（ホーミング回転、チャージエフェクト制御など）
     */
    virtual void OnTick(AActor* Owner, float DeltaTime) const;

    /**
     * [体] 終了時
     * アクション終了時または中断時の後始末（当たり判定OFF、フラグ解除など）
     */
    virtual void OnDeactivate(AActor* Owner) const;
};