#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PROVirtualEmulatorComponent.generated.h"

// 幻覚のON/OFF, 強制スコアの数値をセットにした構造体
USTRUCT(BlueprintType)
struct FScoreOverrideData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Emulator")
        bool bIsActive = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Emulator")
        float OverrideScore = 0.0f;
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class AICHARACTERTOOLKIT_API UPROVirtualEmulatorComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UPROVirtualEmulatorComponent();
    
    // アクション名をキーにして幻覚データを保存する辞書
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Emulator")
        TMap<FName, FScoreOverrideData> ScoreOverrides;

    // リモコンからスライダーを動かしたときに呼ばれる受付窓口
    UFUNCTION(BlueprintCallable, Category = "Emulator")
        void SetScoreOverride(FName ActionName, bool bInIsActive, float InScore);
};
