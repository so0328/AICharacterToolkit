#include "CUBEFactEmitterComponent.h"
#include "Components/SphereComponent.h"
#include "CUBEActionManagerComponent.h"
#include "GameFramework/Actor.h"

UFactEmitterComponent::UFactEmitterComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    DetectionRadius = 0.0f;
}

void UFactEmitterComponent::InitializeEmitter(float InRadius, const FGameplayTagQuery& InQuery, const TArray<UCUBEActionDefinition*>& InActions, USphereComponent* InSphereComp)
{
    DetectionRadius = InRadius;
    FilterQuery = InQuery;

    // TObjectPtrの配列へ安全に詰め替える
    AffordanceActions.Empty();
    for (UCUBEActionDefinition* ActionDef : InActions)
    {
        if (ActionDef)
        {
            AffordanceActions.Add(ActionDef);
        }
    }

    if (InSphereComp)
    {
        TriggerSphere = InSphereComp;
        TriggerSphere->SetSphereRadius(DetectionRadius);

        // 重複バインドを防ぐために一度Clearしてから追加
        TriggerSphere->OnComponentBeginOverlap.RemoveDynamic(this, &UFactEmitterComponent::OnOverlapBegin);
        TriggerSphere->OnComponentEndOverlap.RemoveDynamic(this, &UFactEmitterComponent::OnOverlapEnd);

        TriggerSphere->OnComponentBeginOverlap.AddDynamic(this, &UFactEmitterComponent::OnOverlapBegin);
        TriggerSphere->OnComponentEndOverlap.AddDynamic(this, &UFactEmitterComponent::OnOverlapEnd);
    }
}

void UFactEmitterComponent::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!OtherActor || OtherActor == GetOwner()) return;

    // 相手がCUBEアクションマネージャーを持っているかどうか
    UCUBEActionManagerComponent* ActionManager = OtherActor->FindComponentByClass<UCUBEActionManagerComponent>();
    if (!ActionManager) return;

    // 相手のz座標が自身より上にあるか
    if (OtherActor->GetActorLocation().Z < GetOwner()->GetActorLocation().Z)
    {
        return;
    }

    // フィルタタグ条件を満たしているか
    if (!FilterQuery.IsEmpty() && !FilterQuery.Matches(ActionManager->ActiveTags))
    {
        return;
    }

    // ActionContextを生成して提供する
    for (auto ActionDef : AffordanceActions)
    {
        if (ActionDef)
        {
            // 有効期限0.0f（範囲内にいる間は無期限）として提供，TargetActorはFEO自身
            ActionManager->AddOrUpdateAction(ActionDef, ECUBEActionSource::FactEmitter, 0.0f, GetOwner());
        }
    }
}

void UFactEmitterComponent::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (!OtherActor || OtherActor == GetOwner()) return;

    UCUBEActionManagerComponent* ActionManager = OtherActor->FindComponentByClass<UCUBEActionManagerComponent>();
    if (!ActionManager) return;

    // 範囲から出たので、渡していたアクションを期限切れにする
    for (auto ActionDef : AffordanceActions)
    {
        if (ActionDef)
        {
            ActionManager->AddOrUpdateAction(ActionDef, ECUBEActionSource::FactEmitter, 0.01f, GetOwner());
        }
    }
}