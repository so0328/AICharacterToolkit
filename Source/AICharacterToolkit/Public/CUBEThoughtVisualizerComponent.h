#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CUBECharacter.h" // FCUBEThoughtLogData と ACUBECharacter の定義のため
#include "CUBEThoughtVisualizerComponent.generated.h"

/*
 * AI思考の可視化用コンポーネント
 * オーナーキャラクターの思考更新デリゲートを購読し、最新の評価スコアをUI（Blueprint）へ伝達する
 */
UCLASS(Blueprintable, ClassGroup = (CUBE), meta = (BlueprintSpawnableComponent))
class AICHARACTERTOOLKIT_API UCUBEThoughtVisualizerComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UCUBEThoughtVisualizerComponent();

protected:
    virtual void BeginPlay() override;

    // キャラクター本体からの思考更新通知を処理するコールバック
    UFUNCTION()
        void OnThoughtUpdatedReceived();

    // BP側のUI（WBP_CUBE_ プレフィックスのウィジェット等）へ最新の思考データを渡すイベント
    UFUNCTION(BlueprintImplementableEvent, Category = "CUBE|AI|Thought")
        void ReceiveThoughtLogs(const TArray<FCUBEThoughtLogData>& ThoughtLogs);
};