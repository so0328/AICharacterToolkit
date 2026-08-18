#include "BTTask/BTTask_CUBE_ContinuousHexMove.h"
#include "CUBEAIController.h"
#include "CUBECharacter.h"
#include "CUBECharacterData.h"
#include "CUBEHexNavigatorSubsystem.h"
#include "CUBEHexUtility.h"
#include "CUBEActionManagerComponent.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "NavigationSystem.h"
#include "Navigation/PathFollowingComponent.h"
#include "GameplayTagContainer.h"

UBTTask_CUBE_ContinuousHexMove::UBTTask_CUBE_ContinuousHexMove()
{
    NodeName = "Continuous Hex Move";
    bNotifyTick = true;
}

uint16 UBTTask_CUBE_ContinuousHexMove::GetInstanceMemorySize() const
{
    return sizeof(FContinuousHexMoveTaskMemory);
}

EBTNodeResult::Type UBTTask_CUBE_ContinuousHexMove::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    FContinuousHexMoveTaskMemory* MyMemory = CastInstanceNodeMemory<FContinuousHexMoveTaskMemory>(NodeMemory);

    ACUBEAIController* AIController = Cast<ACUBEAIController>(OwnerComp.GetAIOwner());
    if (!AIController) return EBTNodeResult::Failed;

    ACUBECharacter* Character = Cast<ACUBECharacter>(AIController->GetPawn());
    if (!Character) return EBTNodeResult::Failed;

    UCUBEActionManagerComponent* ActionManager = Character->FindComponentByClass<UCUBEActionManagerComponent>();
    if (!ActionManager || !ActionManager->CurrentActiveAction.Definition)
    {
        return EBTNodeResult::Failed;
    }

    // キャッシュに保存
    MyMemory->CachedAIController = AIController;
    MyMemory->CachedCharacter = Character;
    MyMemory->CachedActionManager = ActionManager;

    FVector TargetLocation = ActionManager->CurrentActiveAction.TargetLocation;

    // 規範05：空間情報の知覚と適応
    if (Character->CharacterData && Character->CharacterData->ActiveNorms.Contains(ECUBENormType::Norm05))
    {
        FVector NextStepLoc;

        if (FindBestNextHexStep(AIController, Character, TargetLocation, NextStepLoc))
        {
            UAIBlueprintHelperLibrary::SimpleMoveToLocation(AIController, NextStepLoc);
            return EBTNodeResult::InProgress;
        }
    }
    else
    {
        UAIBlueprintHelperLibrary::SimpleMoveToLocation(AIController, TargetLocation);
        return EBTNodeResult::InProgress;
    }

    return EBTNodeResult::Failed;
}

void UBTTask_CUBE_ContinuousHexMove::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    FContinuousHexMoveTaskMemory* MyMemory = CastInstanceNodeMemory<FContinuousHexMoveTaskMemory>(NodeMemory);

    ACUBEAIController* AIController = MyMemory->CachedAIController.Get();
    ACUBECharacter* Character = MyMemory->CachedCharacter.Get();
    UCUBEActionManagerComponent* ActionManager = MyMemory->CachedActionManager.Get();

    if (!AIController || !Character || !ActionManager || !ActionManager->CurrentActiveAction.Definition)
    {
        FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
        return;
    }

    FVector TargetLocation = ActionManager->CurrentActiveAction.TargetLocation;
    UPathFollowingComponent* PathComp = AIController->GetPathFollowingComponent();

    // 規範05の判定
    bool bHasNorm05 = Character->CharacterData && Character->CharacterData->ActiveNorms.Contains(ECUBENormType::Norm05);

    if (!bHasNorm05)
    {
        // --- 規範OFF: 通常のMoveToモードの完了監視 ---
        if (PathComp && PathComp->GetStatus() == EPathFollowingStatus::Idle)
        {            
            ActionManager->ConsumeAction(ActionManager->CurrentActiveAction.Definition);

            FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
        }
        return;
    }

    // --- 規範ON: 連続Hex移動モードの監視と先読み ---
    if (FVector::Dist2D(Character->GetActorLocation(), TargetLocation) <= AcceptableRadius)
    {
        ActionManager->ConsumeAction(ActionManager->CurrentActiveAction.Definition);

        FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
        return;
    }

    if (PathComp)
    {
        float DistanceToCurrentGoal = FVector::Dist2D(Character->GetActorLocation(), PathComp->GetPathDestination());

        if (PathComp->GetStatus() == EPathFollowingStatus::Idle || DistanceToCurrentGoal < 80.0f)
        {
            FVector NextStepLoc;
            if (FindBestNextHexStep(AIController, Character, TargetLocation, NextStepLoc))
            {
                UAIBlueprintHelperLibrary::SimpleMoveToLocation(AIController, NextStepLoc);
            }
            else
            {
                FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
            }
        }
    }
}

bool UBTTask_CUBE_ContinuousHexMove::FindBestNextHexStep(ACUBEAIController* AIController, ACUBECharacter* Character, FVector TargetDestination, FVector& OutNextStepLocation)
{
    UCUBEHexNavigatorSubsystem* HexNav = Character->GetWorld()->GetSubsystem<UCUBEHexNavigatorSubsystem>();
    if (!HexNav) return false;

    FCUBEHexIndex CurrentHex = UCUBEHexUtility::WorldToHex(Character->GetActorLocation(), HexNav->GlobalHexSize);
    TArray<FCUBEHexIndex> Neighbors = UCUBEHexUtility::GetNeighbors(CurrentHex);

    float BestScore = -MAX_flt;
    bool bFoundValidStep = false;
    FCUBEHexIndex BestHex;

    static const FGameplayTag TagDanger = FGameplayTag::RequestGameplayTag(FName("Meaning.Danger"));

    for (const FCUBEHexIndex& Neighbor : Neighbors)
    {
        FVector HexCenter = UCUBEHexUtility::HexToWorld(Neighbor, HexNav->GlobalHexSize, Character->GetActorLocation().Z);

        float DistanceToTarget = FVector::Dist2D(HexCenter, TargetDestination);

        // ベーススコア（目的地に近いほど高い）
        float Score = -DistanceToTarget;

        // 主観評価
        if (HexNav->FactMatrix.Contains(Neighbor))
        {
            const TMap<FName, float>& HexFacts = HexNav->FactMatrix[Neighbor];

            for (const auto& FactPair : HexFacts)
            {
                FName FactName = FactPair.Key;
                float Intensity = FactPair.Value;

                // FName（物理情報）をFGameplayTagに変換
                FGameplayTag FactTag = FGameplayTag::RequestGameplayTag(FactName, false);

                if (FactTag.IsValid())
                {
                    if (const FGameplayTag* MeaningTag = Character->CharacterData->PerceptionMap.Find(FactTag))
                    {
                        if (MeaningTag->MatchesTag(TagDanger))
                        {
                            Score -= (Intensity * 100.0f);
                        }
                    }
                }
            }
        }

        if (Score > BestScore)
        {
            BestScore = Score;
            BestHex = Neighbor;
            bFoundValidStep = true;
        }
    }

    if (bFoundValidStep)
    {
        OutNextStepLocation = UCUBEHexUtility::HexToWorld(BestHex, HexNav->GlobalHexSize, Character->GetActorLocation().Z);
        return true;
    }

    return false;
}