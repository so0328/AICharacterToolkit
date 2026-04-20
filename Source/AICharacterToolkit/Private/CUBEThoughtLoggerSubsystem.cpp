#include "CUBEThoughtLoggerSubsystem.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonSerializer.h"
#include "Policies/CondensedJsonPrintPolicy.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"

void UCUBEThoughtLoggerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    LogLines.Empty();
}

void UCUBEThoughtLoggerSubsystem::Deinitialize()
{
    if (LogLines.Num() > 0)
    {
        // ログの保存先パスを構築 (Saved/Logs/YYYYMMDD/)
        const FString DateStr = FDateTime::Now().ToString(TEXT("%Y%m%d"));
        const FString Directory = FPaths::ProjectSavedDir() / TEXT("Logs") / DateStr;

        IFileManager::Get().MakeDirectory(*Directory, true);

        // 既存ファイルを検索して連番を付与 (ThoughtHistory_YYYYMMDD_XXX.log)
        TArray<FString> ExistingFiles;
        IFileManager::Get().FindFiles(ExistingFiles, *(Directory / TEXT("ThoughtHistory_*.log")), true, false);
        const int32 SequenceNum = ExistingFiles.Num() + 1;

        const FString FileName = FString::Printf(TEXT("ThoughtHistory_%s_%03d.log"), *DateStr, SequenceNum);
        const FString FilePath = Directory / FileName;

        // JSON Lines形式（1行1JSON）として出力するため改行で結合
        const FString FinalOutput = FString::Join(LogLines, TEXT("\n"));

        FFileHelper::SaveStringToFile(FinalOutput, *FilePath, FFileHelper::EEncodingOptions::ForceUTF8);

        UE_LOG(LogTemp, Warning, TEXT("Thought logs saved to: %s"), *FilePath);
    }

    Super::Deinitialize();
}

void UCUBEThoughtLoggerSubsystem::RecordThoughtLog(const FString& CharacterID, const FString& CharacterDispName, const TArray<FCUBEThoughtLogData>& Logs)
{
    TSharedPtr<FJsonObject> LogEntry = MakeShareable(new FJsonObject());

    LogEntry->SetStringField(TEXT("Time"), FDateTime::Now().ToString());
    LogEntry->SetStringField(TEXT("Character"), CharacterID);
    LogEntry->SetStringField(TEXT("CharacterDisp_Name"), CharacterDispName);

    TArray<TSharedPtr<FJsonValue>> ThoughtArray;
    for (const FCUBEThoughtLogData& Data : Logs)
    {
        TSharedPtr<FJsonObject> ThoughtObj = MakeShareable(new FJsonObject());
        ThoughtObj->SetStringField(TEXT("Action"), Data.ActionName.ToString());
        ThoughtObj->SetNumberField(TEXT("Score"), Data.Score);

        ThoughtArray.Add(MakeShareable(new FJsonValueObject(ThoughtObj)));
    }

    LogEntry->SetArrayField(TEXT("Thoughts"), ThoughtArray);

    // Condensed（改行・インデント無し）で文字列化してオンメモリに蓄積
    FString OutputString;
    TSharedRef<TJsonWriter<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>> Writer = TJsonWriterFactory<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>::Create(&OutputString);
    FJsonSerializer::Serialize(LogEntry.ToSharedRef(), Writer);

    LogLines.Add(OutputString);
}