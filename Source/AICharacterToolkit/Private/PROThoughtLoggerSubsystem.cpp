#include "PROThoughtLoggerSubsystem.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonSerializer.h"
#include "Policies/CondensedJsonPrintPolicy.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"

void UPROThoughtLoggerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);

    LogLines.Empty();
}

void UPROThoughtLoggerSubsystem::RecordThoughtLog(const FString& CharacterID, const FString& CharacterDispName, const TArray<FThoughtLogData>& Logs)
{
    // 1回分のログを作る
    TSharedPtr<FJsonObject> LogEntry = MakeShareable(new FJsonObject());
    LogEntry->SetStringField("Time", FDateTime::Now().ToString());

    // 時間とキャラクター名を書き込む
    LogEntry->SetStringField("Character", CharacterID);
    LogEntry->SetStringField("CharacterDisp_Name", CharacterDispName);


    // 思考の内訳を配列にして書き込む
    TArray<TSharedPtr<FJsonValue>> ThoughtArray;
    for (const FThoughtLogData& Data : Logs)
    {
        TSharedPtr<FJsonObject> ThoughtObj = MakeShareable(new FJsonObject());
        ThoughtObj->SetStringField("Action", Data.ActionName.ToString());
        ThoughtObj->SetNumberField("Score", Data.Score);
        ThoughtArray.Add(MakeShareable(new FJsonValueObject(ThoughtObj)));
    }

    LogEntry->SetArrayField("Thoughts", ThoughtArray);

    // 改行なしの1行文字列に圧縮する
    FString OutputString;
    TSharedRef<TJsonWriter<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>> Writer = TJsonWriterFactory<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>::Create(&OutputString);
    FJsonSerializer::Serialize(LogEntry.ToSharedRef(), Writer);

    // 全体のログ配列に追加
    LogLines.Add(OutputString);
}

void UPROThoughtLoggerSubsystem::Deinitialize()
{
    // ゲーム終了時に溜まったログを書き出す
    if (LogLines.Num() > 0)
    {
        // 日付文字列を作成
        FString DateStr = FDateTime::Now().ToString(TEXT("%Y%m%d"));

        // 保存先ディレクトリ
        FString Directory = FPaths::ProjectSavedDir() / TEXT("Logs") / DateStr;

        // フォルダが存在しなければ作成
        IFileManager::Get().MakeDirectory(*Directory, true);

        // "ThoughtHistory_*.log" を検索して連番を決める
        TArray<FString> ExistingFiles;
        IFileManager::Get().FindFiles(ExistingFiles, *(Directory / TEXT("ThoughtHistory_*.log")), true, false);
        int32 SequenceNum = ExistingFiles.Num() + 1;    // ファイル数+1 を連番にする

        // ファイル名の決定（例：ThoughtHistory_20260101_001.log）
        FString FileName = FString::Printf(TEXT("ThoughtHistory_%s_%03d.log"), *DateStr, SequenceNum);
        FString FilePath = Directory / FileName;

        // 溜まった１行ログの配列を改行でつなぎ，１つのテキストにする
        FString FinalOutput = FString::Join(LogLines, TEXT("\n"));

        // UTF-8形式で保存
        FFileHelper::SaveStringToFile(FinalOutput, *FilePath, FFileHelper::EEncodingOptions::ForceUTF8);

        UE_LOG(LogTemp, Warning, TEXT("Thought logs saved to: %s"), *FilePath)
    }

    Super::Deinitialize();
}