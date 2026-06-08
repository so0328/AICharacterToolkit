#include "BTTask/BTTask_CUBE_PlayDictionaryMontage.h"
#include "AIController.h"
#include "GameFramework/Character.h"
#include "Animation/AnimInstance.h"
#include "CUBEEquipmentDataAsset.h"
#include "CUBEActionDefinition.h"
#include "CUBEActionManagerComponent.h"

UBTTask_CUBE_PlayDictionaryMontage::UBTTask_CUBE_PlayDictionaryMontage()
{
    NodeName = "Play Dictionary Montage";
    bCreateNodeInstance = true;
    SearchSource = ECUBEMontageSearchSource::ActionIdentityTags;
}

EBTNodeResult::Type UBTTask_CUBE_PlayDictionaryMontage::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AAIController* AIController = OwnerComp.GetAIOwner();
    ACharacter* Character = AIController ? Cast<ACharacter>(AIController->GetPawn()) : nullptr;
    if (!Character) return EBTNodeResult::Failed;

    UCUBEActionManagerComponent* ActionManager = Character->FindComponentByClass<UCUBEActionManagerComponent>();
    if (!ActionManager) return EBTNodeResult::Failed;

    FGameplayTagContainer SearchTags;

    // --- タグの取得 ---
    if (SearchSource == ECUBEMontageSearchSource::EquipmanetTags)
    {
        // 装備タグの取得
        if (ActionManager->CurrentEquipmentData)
        {
            SearchTags = ActionManager->CurrentEquipmentData->OwnedTags;
        }
        else
        {
            SearchTags.AddTag(FGameplayTag::RequestGameplayTag(FName("Weapon.Category.None")));
        }
    }
    else if (SearchSource == ECUBEMontageSearchSource::ActionIdentityTags)
    {
        // アクションタグの取得
        if (ActionManager->CurrentActiveAction.Definition)
        {
            SearchTags.AppendTags(ActionManager->CurrentActiveAction.Definition->IdentityTags);
        }
    }

    // --- アニメーションの再生 ---
    UAnimMontage* MontageToPlay = ActionManager->GetMontageFromDictionary(SearchTags);
    if (!MontageToPlay) return EBTNodeResult::Failed;

    UAnimInstance* AnimInstance = Character->GetMesh()->GetAnimInstance();
    if (AnimInstance)
    {
        CachedOwnerComp = &OwnerComp;
        PlayingMontage = MontageToPlay;

        AnimInstance->OnMontageEnded.AddDynamic(this, &UBTTask_CUBE_PlayDictionaryMontage::OnMontageEnded);

        float PlayDuration = Character->PlayAnimMontage(MontageToPlay);
        if (PlayDuration > 0.0f)
        {
            return EBTNodeResult::InProgress;
        }
        else 
        {
            AnimInstance->OnMontageEnded.RemoveDynamic(this, &UBTTask_CUBE_PlayDictionaryMontage::OnMontageEnded);
            CachedOwnerComp = nullptr;
            PlayingMontage = nullptr;
            return EBTNodeResult::Failed;
        }
    }

    return EBTNodeResult::Failed;
}

EBTNodeResult::Type UBTTask_CUBE_PlayDictionaryMontage::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    if (CachedOwnerComp)
    {
        AAIController* AIController = CachedOwnerComp->GetAIOwner();
        ACharacter* Character = AIController ? Cast<ACharacter>(AIController->GetPawn()) : nullptr;

        if (Character && Character->GetMesh()->GetAnimInstance())
        {
            Character->GetMesh()->GetAnimInstance()->OnMontageEnded.RemoveDynamic(this, &UBTTask_CUBE_PlayDictionaryMontage::OnMontageEnded);
            Character->StopAnimMontage();
        }
        CachedOwnerComp = nullptr;
    }

    return EBTNodeResult::Aborted;
}

void UBTTask_CUBE_PlayDictionaryMontage::OnMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
    if (Montage != PlayingMontage)
    {
        return;
    }

    if (CachedOwnerComp)
    {
        AAIController* AIController = CachedOwnerComp->GetAIOwner();
        ACharacter* Character = AIController ? Cast<ACharacter>(AIController->GetPawn()) : nullptr;

        if (Character && Character->GetMesh()->GetAnimInstance())
        {
            Character->GetMesh()->GetAnimInstance()->OnMontageEnded.RemoveDynamic(this, &UBTTask_CUBE_PlayDictionaryMontage::OnMontageEnded);
        }

        FinishLatentTask(*CachedOwnerComp, bInterrupted ? EBTNodeResult::Failed : EBTNodeResult::Succeeded);
        CachedOwnerComp = nullptr;
        PlayingMontage = nullptr;
    }
}