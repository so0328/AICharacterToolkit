#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "GameplayTagContainer.h"
#include "CUBEAIController.generated.h"

class UAIPerceptionComponent;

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
    // 個別記憶領域
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "CUBE|AI|Memory")
        TMap<FGameplayTag, float> ExpLog;

    // 視覚・聴覚などの知覚管理コンポーネント
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CUBE|AI|Perception")
        TObjectPtr<UAIPerceptionComponent> AIPerceptionComp;
};