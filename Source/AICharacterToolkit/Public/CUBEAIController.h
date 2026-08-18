#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "GameplayTagContainer.h"
#include "CUBEAIController.generated.h"

class UAIPerceptionComponent;
class UBlackboatdComponent;
class UCUBEWillComponent;

/*
*   個体が知覚・翻訳した情報の記憶レコード
*/
USTRUCT(BlueprintType)
struct FCUBEMemoryRecord
{
    GENERATED_BODY()

    // 認識した対象の実体
    UPROPERTY(BlueprintReadWrite, Category = "CUBE|Memory")
        TObjectPtr<AActor> TargetActor = nullptr;

    // 最後に確認した座標
    UPROPERTY(BlueprintReadWrite, Category = "CUBE|Meomory")
        FVector LastKnownLocation = FVector::ZeroVector;

    // 記憶が消去される時間
    UPROPERTY(BlueprintReadWrite, Category = "CUBE|Memory")
        float ExpirationTime = 0.0f;

    bool operator==(const FCUBEMemoryRecord& Other) const
    {
        return TargetActor == Other.TargetActor;
    }
};

/*
*   記憶配列のラッパー構造体
*/
USTRUCT(BlueprintType)
struct FCUBEMemoryRecordContainer
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, Category = "CUBE|Memory")
        TArray<FCUBEMemoryRecord> Records;
};

/*
 * 汎用AIコントローラー
 * キャラクターに憑依した際、共通DA (UCUBECharacterData) からAIロジックを取得して実行する
 */
UCLASS()
class AICHARACTERTOOLKIT_API ACUBEAIController : public AAIController
{
    GENERATED_BODY()

public:
    ACUBEAIController();

protected:
    virtual void OnPossess(APawn* InPawn) override;

public:
    // --- 目的管理 ---
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CUBE|AI|Will")
        TObjectPtr<UCUBEWillComponent> WillComponent;

    // Willへの過剰通知を防ぐためのフラグ
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CUBE|AI|Will")
        bool bIsIdleState = false;

    // Core(EvaluateActions)から最高スコアを受け取る
    UFUNCTION(BlueprintCallable, Category = "CUBE|AI|Will")
        void NotifyCoreScore(float HighestScore);

    // --- 個別記憶領域 ---

    // 行動履歴・飽き管理
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "CUBE|AI|Memory")
        TMap<FGameplayTag, float> ExpLog;

    // 環境知覚・対象管理
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "CUBE|AI|Memory")
        TMap<FGameplayTag, FCUBEMemoryRecordContainer> ActiveMemories;

    // 古い記憶を破棄する処理
    UFUNCTION(BlueprintCallable, Category = "CUBE|AI|Memory")
        void CleanUpExpiredMemories();

    // --- ブラックボード連携 ---

    // どの記憶タグを，どのBBキーに書き込むかの辞書
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "CUBE|AI|Memory")
        TMap<FGameplayTag, FName> MemoryToBlackboardMap;

    // 記憶の追加とBBへの書き込みを同時に行う
    UFUNCTION(BlueprintCallable, Category = "CUBE|AI|Memory")
        void AddOrUpdateMemory(FGameplayTag MeaningTag, const FCUBEMemoryRecord& NewRecord);
};