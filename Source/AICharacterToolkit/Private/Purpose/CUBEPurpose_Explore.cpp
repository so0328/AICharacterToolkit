#include "Purpose/CUBEPurpose_Explore.h"
#include "CUBEAIController.h"
#include "CUBEActionManagerComponent.h"
#include "CUBEActionDefinition.h"
#include "CUBEHexNavigatorSubsystem.h"
#include "NavigationSystem.h"

UCUBEPurpose_Explore::UCUBEPurpose_Explore()
{
    PurposeName = TEXT("Explore");
    BaseScore = 30.0f;
}

float UCUBEPurpose_Explore::CalculateScore_Implementation(ACUBEAIController* AIController) const
{
    return BaseScore;
}

void UCUBEPurpose_Explore::PushActionToDeck_Implementation(ACUBEAIController* AIController, UCUBEActionManagerComponent* ActionManager)
{
    if (!AIController || !ActionManager || !MoveActionDef) return;

    APawn* OwnerPawn = AIController->GetPawn();
    if (!OwnerPawn) return;

    for (int32 i = ActionManager->ActiveActionDeck.Num() - 1; i >= 0; --i)
    {
        if (ActionManager->ActiveActionDeck[i].Definition == MoveActionDef)
        {
            ActionManager->ActiveActionDeck.RemoveAtSwap(i);
        }
    }

    FName AvoidFactTag;
    if (bExploreGlobal)
    {
        AvoidFactTag = FName("Fact.Visited.Global");
    }
    else
    {
        // 自身の足跡を識別する
        FString PersonalFactString = FString::Printf(TEXT("Fact.Visited.%s"), *OwnerPawn->GetName());
        AvoidFactTag = FName(*PersonalFactString);
    }

    UWorld* World = OwnerPawn->GetWorld();
    FVector CurrentLoc = OwnerPawn->GetActorLocation();
    FVector TargetDestination = CurrentLoc;
    bool bFoundValidDestination = false;

    if (World)
    {
        UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(World);
        UCUBEHexNavigatorSubsystem* HexNav = World->GetSubsystem<UCUBEHexNavigatorSubsystem>();

        if (NavSys && HexNav)
        {
            const int32 MaxAttempts = 10;
            bool bFoundUnvisited = false;

            for (int32 i = 0; i < MaxAttempts; ++i)
            {
                FNavLocation RandomNavLoc;

                if (NavSys->GetRandomReachablePointInRadius(CurrentLoc, ExploreMaxDistance, RandomNavLoc))
                {
                    float Dist2D = FVector::Dist2D(CurrentLoc, RandomNavLoc.Location);
                    if (Dist2D >= ExploreMinDistance)
                    {
                        TargetDestination = RandomNavLoc.Location;
                        bFoundValidDestination = true;

                        FCUBEHexIndex SampleIndex = UCUBEHexUtility::WorldToHex(TargetDestination, HexNav->GlobalHexSize);

                        if (!HexNav->FactMatrix.Contains(SampleIndex) || !HexNav->FactMatrix[SampleIndex].Contains(AvoidFactTag))
                        {
                            bFoundUnvisited = true;
                            break;
                        }
                    }
                }
            }

            if (!bFoundUnvisited && GEngine)
            {
                GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Orange, TEXT("Will：遠方の既知の地点へ向かいます"));
            }
        }
    }

    if (!bFoundValidDestination)
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("Will：移動できる範囲が見つかりませんでした"));
        }

        return;
    }

    FCUBEActionContext NewContext;
    NewContext.Definition = MoveActionDef;
    NewContext.TargetLocation = TargetDestination;
    NewContext.OwnerActor = OwnerPawn;
    NewContext.SourceType = ECUBEActionSource::FactEmitter;

    ActionManager->ActiveActionDeck.Add(NewContext);

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, FString::Printf(TEXT("Will: PushActionToDeck -> Pushed Explore Move to %s"), *TargetDestination.ToString()));
    }
}