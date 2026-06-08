#include "AnimNotifyState/AnimNotifyState_CUBE_WeaponTrace.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/ShapeComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Engine/World.h"
#include "CUBECharacter.h"
#include "CUBEEquipmentDataAsset.h"
#include "CUBEActionManagerComponent.h"
#include "CUBEActionDefinition.h"
#include "CUBEStateChangeSubsystem.h"

UAnimNotifyState_CUBE_WeaponTrace::UAnimNotifyState_CUBE_WeaponTrace()
{
}

void UAnimNotifyState_CUBE_WeaponTrace::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
    Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
    if (!MeshComp) return;

    ACUBECharacter* OwnerCharacter = Cast<ACUBECharacter>(MeshComp->GetOwner());
    if (!OwnerCharacter) return;

    UCUBEActionManagerComponent* ActionManager = OwnerCharacter->ActionManager;
    if (!ActionManager) return;

    ActionManager->ClearHitTargets();

    if (ActionManager->CurrentEquipmentActor)
    {
        TArray<UShapeComponent*> ShapeComps;
        ActionManager->CurrentEquipmentActor->GetComponents<UShapeComponent>(ShapeComps);

        for (UShapeComponent* Shape : ShapeComps)
        {
            if (Shape && Shape->ComponentHasTag(FName("WeaponCollision")))
            {
                Shape->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
            }
        }
    }
}

void UAnimNotifyState_CUBE_WeaponTrace::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
    Super::NotifyEnd(MeshComp, Animation, EventReference);
    if (!MeshComp) return;

    ACUBECharacter* OwnerCharacter = Cast<ACUBECharacter>(MeshComp->GetOwner());
    if (!OwnerCharacter) return;

    UCUBEActionManagerComponent* ActionManager = OwnerCharacter->ActionManager;
    if (!ActionManager || !ActionManager->CurrentActiveAction.Definition || !ActionManager->CurrentEquipmentActor) return;

    if (ActionManager->CurrentEquipmentActor)
    {
        TArray<UShapeComponent*> ShapeComps;
        ActionManager->CurrentEquipmentActor->GetComponents<UShapeComponent>(ShapeComps);

        for (UShapeComponent* Shape : ShapeComps)
        {
            if (Shape && Shape->ComponentHasTag(FName("WeaponCollision")))
            {
                Shape->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            }
        }
    }
}
