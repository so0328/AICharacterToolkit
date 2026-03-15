#include "PROVirtualEmulatorComponent.h"

UPROVirtualEmulatorComponent::UPROVirtualEmulatorComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}


void UPROVirtualEmulatorComponent::SetScoreOverride(FName ActionName, bool bInIsActive, float InScore)
{
    FScoreOverrideData& Data = ScoreOverrides.FindOrAdd(ActionName);

    Data.bIsActive = bInIsActive;
    Data.OverrideScore = InScore;   // ê≥ãKâªÇ≥ÇÍÇΩílÇ™ì¸ÇÈ
}