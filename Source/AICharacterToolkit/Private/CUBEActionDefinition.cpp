#include "CUBEActionDefinition.h"
#include "CUBECharacter.h"
#include "CUBECharacterData.h"
#include "Interface/CombatInterface.h"
#include "GameFramework/Actor.h"

UCUBEActionDefinition::UCUBEActionDefinition()
{
    BaseScore = 50.0f;
    MaxRange = 300.0f;
    CooldownTime = 5.0f;
    MovementPolicy = ECUBEMovementPolicy::None;
}

/* * ---------------------------------------------------------
 * 思考 (Brain)
 * ---------------------------------------------------------
 */
float UCUBEActionDefinition::CalculateScore(const FCUBEActionContext& Context) const
{
    float FinalScore = BaseScore;

    if (Context.OwnerActor)
    {
        if (ACUBECharacter* OwnerCharacter = Cast<ACUBECharacter>(Context.OwnerActor))
        {
            if (UCUBECharacterData* CharData = OwnerCharacter->CharacterData)
            {
                FinalScore += (CharData->Proactive * ProactiveWeight);
                FinalScore += (CharData->Conservative * ConservativeWeight);
                FinalScore += (CharData->Rational * RationalWeight);
                FinalScore += (CharData->Coorperative * CoorperativeWeight);
            }
        }
    }

    return FinalScore;
}

/* * ---------------------------------------------------------
 * 実行 (Body)
 * ---------------------------------------------------------
 */
void UCUBEActionDefinition::OnActivate(const FCUBEActionContext& Context) const
{
    AActor* Owner = Context.OwnerActor;
    if (Owner && Owner->Implements<UCombatInterface>())
    {
        ICombatInterface::Execute_SetWeaponCollision(Owner, true);
    }
}

void UCUBEActionDefinition::OnTick(const FCUBEActionContext& Context, float DeltaTime) const
{
}

void UCUBEActionDefinition::OnDeactivate(const FCUBEActionContext& Context) const
{
    AActor* Owner = Context.OwnerActor;
    if (Owner && Owner->Implements<UCombatInterface>())
    {
        ICombatInterface::Execute_SetWeaponCollision(Owner, false);
    }
}