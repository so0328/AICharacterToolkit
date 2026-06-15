#include "CUBEWillComponent.h"
#include "CUBEPurposeBase.h"
#include "CUBECharacter.h"
#include "CUBEAIController.h"
#include "CUBEActionManagerComponent.h"

UCUBEWillComponent::UCUBEWillComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    CurrentActivePurpose = nullptr;
}

void UCUBEWillComponent::EvaluateWill()
{
    if (PurposeCatalog.IsEmpty())
    {
        return;
    }

    ACUBEAIController* AIController = Cast<ACUBEAIController>(GetOwner());
    if (!AIController) return;

    ACUBECharacter* OwnerCharacter = Cast<ACUBECharacter>(AIController->GetPawn());
    if (!OwnerCharacter || !OwnerCharacter->ActionManager) return;

    UCUBEPurposeBase* BestPurpose = nullptr;
    float HighestScore = -1.0f;

    for (UCUBEPurposeBase* Purpose : PurposeCatalog)
    {
        if (Purpose)
        {
            float CurrentScore = Purpose->CalculateScore(AIController);

            if (CurrentScore > HighestScore)
            {
                HighestScore = CurrentScore;
                BestPurpose = Purpose;
            }
        }
    }

    if (BestPurpose)
    {
        CurrentActivePurpose = BestPurpose;

        BestPurpose->PushActionToDeck(AIController, OwnerCharacter->ActionManager);
    }
}