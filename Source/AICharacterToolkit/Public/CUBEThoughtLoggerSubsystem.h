#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "CUBECharacter.h" 
#include "CUBEThoughtLoggerSubsystem.generated.h"

/*
 * AI思考ログ管理サブシステム
 * ゲームプレイ中の各キャラクターの思考結果（スコア）を受け取り、メモリに蓄積する。
 * ゲーム終了時（Deinitialize）に JSON Lines 形式のログファイルとして一括出力を行う。
 */
UCLASS()
class AICHARACTERTOOLKIT_API UCUBEThoughtLoggerSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    // USubsystem Interface
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    // 各キャラクターから思考更新のタイミングで呼び出される受付口
    void RecordThoughtLog(const FString& CharacterID, const FString& CharacterDispName, const TArray<FCUBEThoughtLogData>& Logs);

private:
    // ディスクアクセス負荷を下げるため、出力直前まで保持しておくJSON文字列のバッファ
    TArray<FString> LogLines;
};