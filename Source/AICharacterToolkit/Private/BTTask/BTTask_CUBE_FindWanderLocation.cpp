#include "BTTask/BTTask_CUBE_FindWanderLocation.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "CUBECharacter.h"
#include "CUBECharacterData.h"
#include "CUBEHexUtility.h"
#include "CUBEHexNavigatorSubsystem.h"

UBTTask_CUBE_FindWanderLocation::UBTTask_CUBE_FindWanderLocation()
{
    NodeName = "Find Wander Location";

    TargetLocationKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_CUBE_FindWanderLocation, TargetLocationKey));
}

EBTNodeResult::Type UBTTask_CUBE_FindWanderLocation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AAIController* AIController = OwnerComp.GetAIOwner();
    if (!AIController) return EBTNodeResult::Failed;

    ACUBECharacter* OwnerCharacter = Cast<ACUBECharacter>(AIController->GetPawn());
    if (!OwnerCharacter || !OwnerCharacter->CharacterData) return EBTNodeResult::Failed;

    // 性格パラメータを取得する
    int32 Proactive = OwnerCharacter->CharacterData->Proactive;
    int32 Conservative = OwnerCharacter->CharacterData->Conservative;

    // 移動半径を動的に計算する
    float SearchRadius = BaseRadius + (Proactive * 100.0f) - (Conservative * 100.0f);
    SearchRadius = FMath::Max(300.0f, SearchRadius);

    // --- Hex空間を使った目的地計算 ---

    float CurrentHexSize = 200.0f;
    if (UCUBEHexNavigatorSubsystem* Navigator = OwnerCharacter->GetWorld()->GetSubsystem<UCUBEHexNavigatorSubsystem>())
    {
        CurrentHexSize = Navigator->GlobalHexSize;
    }

    int32 RadiusInHexes = FMath::RoundToInt(SearchRadius / CurrentHexSize);

    FCUBEHexIndex CurrentHex = UCUBEHexUtility::WorldToHex(OwnerCharacter->GetActorLocation(), CurrentHexSize);

    int32 QOffset = FMath::RandRange(-RadiusInHexes, RadiusInHexes);
    int32 ROffset = FMath::RandRange(-RadiusInHexes, RadiusInHexes);
    FCUBEHexIndex TargetHex(CurrentHex.Q + QOffset, CurrentHex.R + ROffset);

    FVector RandomLocation = UCUBEHexUtility::HexToWorld(TargetHex, CurrentHexSize, OwnerCharacter->GetActorLocation().Z);

    OwnerComp.GetBlackboardComponent()->SetValueAsVector(TargetLocationKey.SelectedKeyName, RandomLocation);

    return EBTNodeResult::Succeeded;
}