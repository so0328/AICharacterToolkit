#include "BTTask/BTTask_CUBE_FindWanderLocation.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "CUBECharacter.h"
#include "CUBECharacterData.h"
#include "NavigationSystem.h"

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

    // 最小1mは動くようにする
    SearchRadius = FMath::Max(300.0f, SearchRadius);

    // ランダムな移動座標を取得する
    UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(OwnerCharacter->GetWorld());
    if (!NavSys) return EBTNodeResult::Failed;

    FNavLocation RandomLocation;
    bool bFound = NavSys->GetRandomReachablePointInRadius(OwnerCharacter->GetActorLocation(), SearchRadius, RandomLocation);

    if (bFound)
    {
        OwnerComp.GetBlackboardComponent()->SetValueAsVector(TargetLocationKey.SelectedKeyName, RandomLocation.Location);
        return EBTNodeResult::Succeeded;
    }

    return EBTNodeResult::Failed;
}