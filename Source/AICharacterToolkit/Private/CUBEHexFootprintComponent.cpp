#include "CUBEHexFootprintComponent.h"
#include "CUBEHexUtility.h"
#include "CUBEHexNavigatorSubsystem.h"
#include "GameFramework/Actor.h"

UCUBEHexFootprintComponent::UCUBEHexFootprintComponent()
{
    PrimaryComponentTick.bCanEverTick = false;

    FootprintStrength = 100.0f;
    LastVisitedHex = FCUBEHexIndex(-99999, -99999);
}

void UCUBEHexFootprintComponent::BeginPlay()
{
    Super::BeginPlay();

    if (AActor* Owner = GetOwner())
    {
        if (USceneComponent* RootComp = Owner->GetRootComponent())
        {
            RootComp->TransformUpdated.AddUObject(this, &UCUBEHexFootprintComponent::OnActorMoved);
        }
    }
}

void UCUBEHexFootprintComponent::OnActorMoved(USceneComponent* UpdatedComponent, EUpdateTransformFlags UpdateTransformFlags, ETeleportType Teleport)
{
    if (!UpdatedComponent) return;

    UWorld* World = GetWorld();
    if (!World) return;

    UCUBEHexNavigatorSubsystem* NavSubsystem = World->GetSubsystem<UCUBEHexNavigatorSubsystem>();
    if (!NavSubsystem) return;

    FVector CurrentLocation = UpdatedComponent->GetComponentLocation();
    FCUBEHexIndex CurrentHex = UCUBEHexUtility::WorldToHex(CurrentLocation, NavSubsystem->GlobalHexSize);

    if (CurrentHex == LastVisitedHex)
    {
        return;
    }

    LastVisitedHex = CurrentHex;

    if (BaseFootprintTag.IsValid())
    {
        FString BaseTagStr = BaseFootprintTag.GetTagName().ToString();
        FString FinalTagString = FString::Printf(TEXT("%s.%s"), *BaseTagStr, *GetOwner()->GetName());
        FName FinalTag = FName(*FinalTagString);

        NavSubsystem->AddFactToHex(CurrentHex, FinalTag, FootprintStrength);
    }
}