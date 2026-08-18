#pragma once

#include "CoreMinimal.h"
#include "CUBEPurposeBase.h"
#include "CUBEPurpose_Explore.generated.h"

class UCUBEActionDefinition;

/**
*   目的：未踏領域の探索
*/ 
UCLASS(Blueprintable, EditInlineNew)
class AICHARACTERTOOLKIT_API UCUBEPurpose_Explore : public UCUBEPurposeBase
{
    GENERATED_BODY()

public:
    UCUBEPurpose_Explore();

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "CUBE|Purpose|Explore")
        TObjectPtr<UCUBEActionDefinition> MoveActionDef;

    /**
    *   true : 世界のだれもが未踏の領域
    *   false: 自身が未踏の領域
    *   を目的地とする
    */ 
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "CUBE|Purpose|Explore")
        bool bExploreGlobal = false;

    UPROPERTY(EditDefaultsOnly, BlueprintReadwrite, Category = "CUBE|Purpose|Explore")
        float ExploreMinDistance = 1500.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadwrite, Category = "CUBE|Purpose|Explore")
        float ExploreMaxDistance = 3000.0f;

    // スコア評価
    virtual float CalculateScore_Implementation(ACUBEAIController* AIController) const override;

    virtual void PushActionToDeck_Implementation(ACUBEAIController* AIController, UCUBEActionManagerComponent* ACtionManager) override;
};