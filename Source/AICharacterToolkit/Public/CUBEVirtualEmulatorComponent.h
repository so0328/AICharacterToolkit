#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CUBEActionManagerComponent.h"
#include "CUBEVirtualEmulatorComponent.generated.h"

/*
 * エミュレーター用スコア上書きデータ
 * 特定のアクションのスコアを強制的に上書きするための設定を保持する
 */
USTRUCT(BlueprintType)
struct FCUBEScoreOverrideData
{
    GENERATED_BODY()

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Emulator")
        bool bIsActive = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Emulator")
        float OverrideScore = 0.0f;
};

/*
 * 仮想知覚エミュレーターコンポーネント
 * 開発用UI（エミュレーター）からの入力を受け付け、AIのスコア計算に介入する
 */
UCLASS(ClassGroup = (CUBE), meta = (BlueprintSpawnableComponent))
class AICHARACTERTOOLKIT_API UCUBEVirtualEmulatorComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UCUBEVirtualEmulatorComponent();

    // --- Emulator Data ---

    // アクション名と上書きデータのマッピング
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Emulator")
        TMap<FName, FCUBEScoreOverrideData> ScoreOverrides;

    // --- Emulator Interface ---

    // UIからの入力を受け取り、特定アクションのスコア上書き状態を更新する
    UFUNCTION(BlueprintCallable, Category = "CUBE|Emulator")
        void SetScoreOverride(FName ActionName, bool bInIsActive, float InScore);

    // 現在ActionManagerが保持している，有効な手札をすべて取得する
    UFUNCTION(BlueprintCallable, BlueprintPure, Category = "CUBE|Emulator")
        TArray<UCUBEActionDefinition*> GetCurrentAvailableActions() const;
};