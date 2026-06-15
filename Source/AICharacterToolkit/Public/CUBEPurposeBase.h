#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "CUBEPurposeBase.generated.h"

class ACUBEAIController;
class UCUBEActionManagerComponent;

/**
*   中長期目的のベースクラス
*/
UCLASS(Abstract, BlueprintType, EditInlineNew, DefaultToInstanced)
class AICHARACTERTOOLKIT_API UCUBEPurposeBase : public UObject
{
    GENERATED_BODY()

public:
    UCUBEPurposeBase();

    // 目的名
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "CUBE|Purpose")
        FName PurposeName;

    // 目的の基礎スコア
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "CUBE|Purpose")
        float BaseScore;

    // 現在の状態から，この目的の最終スコアを計算
    UFUNCTION(BlueprintNativeEvent, Category = "CUBE|Purpose")
        float CalculateScore(ACUBEAIController* AIController) const;
        virtual float CalculateScore_Implementation(ACUBEAIController* AIController) const;

        UFUNCTION(BlueprintNativeEvent, Category = "CUBE|Purpose")
            void PushActionToDeck(ACUBEAIController* AIController, UCUBEActionManagerComponent* ActionManager);
            virtual void PushActionToDeck_Implementation(ACUBEAIController* AIController, UCUBEActionManagerComponent* ActionManager);
};