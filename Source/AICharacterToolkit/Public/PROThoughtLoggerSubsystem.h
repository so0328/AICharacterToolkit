#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "PROCharacter.h"
#include "PROThoughtLoggerSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class AICHARACTERTOOLKIT_API UPROThoughtLoggerSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    // キャラクターから思考データを受け取るための受付窓口
    void RecordThoughtLog(const FString& CharacterID, const FString& CharacterDispName, const TArray<FThoughtLogData>& Logs);
	
private:
    // メモリ上にログをためておくためのバインダー
    TArray<FString> LogLines;
};
