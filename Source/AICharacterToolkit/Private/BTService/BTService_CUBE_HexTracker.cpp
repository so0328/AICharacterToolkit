#include "BTService/BTService_CUBE_HexTracker.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "CUBEAIController.h"
#include "CUBECharacter.h"
#include "CUBEHexUtility.h"
#include "CUBEHexNavigatorSubsystem.h"

UBTService_CUBE_HexTracker::UBTService_CUBE_HexTracker()
{
    NodeName = "CUBE: Hex Tracker (Push Request)";
    bNotifyTick = true;
    bNotifyBecomeRelevant = true;

    TargetActorKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_CUBE_HexTracker, TargetActorKey), AActor::StaticClass());
    TargetLocationKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_CUBE_HexTracker, TargetLocationKey));
}

uint16 UBTService_CUBE_HexTracker::GetInstanceMemorySize() const
{
    return sizeof(FHexTrackerMemory);
}

void UBTService_CUBE_HexTracker::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    Super::OnBecomeRelevant(OwnerComp, NodeMemory);

    FHexTrackerMemory* Memory = CastInstanceNodeMemory<FHexTrackerMemory>(NodeMemory);
    if (ACUBEAIController* AIController = Cast<ACUBEAIController>(OwnerComp.GetAIOwner()))
    {
        Memory->CachedCharacter = Cast<ACUBECharacter>(AIController->GetPawn());
    }
}

void UBTService_CUBE_HexTracker::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

    FHexTrackerMemory* Memory = CastInstanceNodeMemory<FHexTrackerMemory>(NodeMemory);
    ACUBECharacter* OwnerCharacter = Memory->CachedCharacter.Get();
    if (!OwnerCharacter) return;

    // 1マスのサイズを取得
    float CurrentHexSize = 200.0f;
    if (UCUBEHexNavigatorSubsystem* Navigator = GetWorld()->GetSubsystem<UCUBEHexNavigatorSubsystem>())
    {
        CurrentHexSize = Navigator->GlobalHexSize;
    }

    FCUBEHexIndex CalculatedIndex = UCUBEHexUtility::WorldToHex(OwnerCharacter->GetActorLocation(), CurrentHexSize);

    // マスを跨いだかチェック
    if (!(CalculatedIndex == OwnerCharacter->CurrentHexIndex))
    {
        OwnerCharacter->CurrentHexIndex = CalculatedIndex;

        UBlackboardComponent* BBComp = OwnerComp.GetBlackboardComponent();
        FVector FinalTargetLocation;

        UObject* RawTargetObj = BBComp->GetValueAsObject(TargetActorKey.SelectedKeyName);

        if (RawTargetObj != Memory->LastRawTargetObject)
        {
            // ターゲットが変わったときだけキャッシュを更新
            Memory->LastRawTargetObject = RawTargetObj;
            Memory->CachedTargetActor = Cast<AActor>(RawTargetObj);
        }

        AActor* TargetActor = Memory->CachedTargetActor.Get();
        if (TargetActor)
        {
            // Actorがいればその現在地へ向かう
            FinalTargetLocation = TargetActor->GetActorLocation();
        }
        else
        {
            // Actorがいなければ座標へ向かう
            FinalTargetLocation = BBComp->GetValueAsVector(TargetLocationKey.SelectedKeyName);
        }

        if (UCUBEHexNavigatorSubsystem* Navigator = GetWorld()->GetSubsystem<UCUBEHexNavigatorSubsystem>())
        {
            Navigator->RequestNavigationUpdate(OwnerCharacter, FinalTargetLocation);
        }
    }
}