#include "BTService/BTService_FindTargetByTag.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Actor.h"
#include "AIController.h"

UBTService_FindTargetByTag::UBTService_FindTargetByTag()
{
    NodeName = "Find Target by Tag";
    Interval = 0.5f; // 0.5•b‚¨‚«‚ÉŒŸõ
    RandomDeviation = 0.1f;
}

void UBTService_FindTargetByTag::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

    UE_LOG(LogTemp, Warning, TEXT("Service is Ticking..."));

    APawn* OwningPawn = OwnerComp.GetAIOwner() ? OwnerComp.GetAIOwner()->GetPawn() : nullptr;
    if (!OwningPawn) return;

    TArray<AActor*> FoundActors;
    UGameplayStatics::GetAllActorsWithTag(GetWorld(), TargetTag, FoundActors);

    UE_LOG(LogTemp, Warning, TEXT("Found Actors with tag '%s': %d"), *TargetTag.ToString(), FoundActors.Num());

    AActor* ClosestActor = nullptr;
    float MinDistSq = FLT_MAX;
    FVector MyLoc = OwningPawn->GetActorLocation();

    for (AActor* Actor : FoundActors)
    {
        if (Actor)
        {
            float DistSq = FVector::DistSquared(MyLoc, Actor->GetActorLocation());
            if (DistSq < MinDistSq)
            {
                MinDistSq = DistSq;
                ClosestActor = Actor;
            }
        }
    }

    UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
    if (BB)
    {
        if (ClosestActor)
        {
            BB->SetValueAsObject(TargetActorKey.SelectedKeyName, ClosestActor);
        }
        else
        {
            BB->ClearValue(TargetActorKey.SelectedKeyName);
        }
    }
}