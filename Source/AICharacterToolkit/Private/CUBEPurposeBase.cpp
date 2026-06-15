#include "CUBEPurposeBase.h"

UCUBEPurposeBase::UCUBEPurposeBase()
{
    PurposeName = NAME_None;
    BaseScore = 0.0f;
}

float UCUBEPurposeBase::CalculateScore_Implementation(ACUBEAIController* AIController) const
{
    return BaseScore;
}

void UCUBEPurposeBase::PushActionToDeck_Implementation(ACUBEAIController* AIController, UCUBEActionManagerComponent* ActionManager)
{

}