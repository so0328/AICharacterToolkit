#include "CUBEFactEmitterComponent.h"
#include "CUBEActionManagerComponent.h"
#include "CUBEHexNavigatorSubsystem.h"
#include "CUBEHexUtility.h"
#include "CUBEHexSpaceVisualizer.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"


UFactEmitterComponent::UFactEmitterComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    DetectionRadius = 0.0f;
}

void UFactEmitterComponent::InitializeEmitter(float InRadius, const FGameplayTagQuery& InQuery, const TArray<UCUBEActionDefinition*>& InActions, const FGameplayTagContainer& InFacts, USphereComponent* InSphereComp)
{
    DetectionRadius = InRadius;
    FilterQuery = InQuery;
    EmittedFacts = InFacts;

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

void UFactEmitterComponent::BeginPlay()
{
    Super::BeginPlay();

    // 発信する事実がない，または半径が設定されていない場合は何もしない
    if (EmittedFacts.IsEmpty() || DetectionRadius <= 0.0f) return;

    UWorld* World = GetWorld();
    if (!World) return;

    UCUBEHexNavigatorSubsystem* NavSubsystem = World->GetSubsystem<UCUBEHexNavigatorSubsystem>();
    if (!NavSubsystem) return;

    float HexSize = NavSubsystem->GlobalHexSize;
    if (HexSize <= 0.0f) return;

    FVector CenterLocation = GetOwner()->GetActorLocation();
    FCUBEHexIndex CenterIndex = UCUBEHexUtility::WorldToHex(CenterLocation, HexSize);

    // 半径をHexマスに変換
    int32 RadiusInHex = FMath::CeilToInt(DetectionRadius / HexSize);

    FCollisionQueryParams TraceParams;
    TraceParams.AddIgnoredActor(GetOwner());

    // 自身の周囲のHexマスを走査
    for (int32 q = -RadiusInHex; q <= RadiusInHex; q++)
    {
        int32 r1 = FMath::Max(-RadiusInHex, -q - RadiusInHex);
        int32 r2 = FMath::Min(RadiusInHex, -q + RadiusInHex);

        for (int32 r = r1; r <= r2; r++)
        {
            FCUBEHexIndex CurrentIndex(CenterIndex.Q + q, CenterIndex.R + r);
            FVector HexCenter = UCUBEHexUtility::HexToWorld(CurrentIndex, HexSize, CenterLocation.Z);

            FHitResult GroundHit;
            FVector TraceStart = HexCenter + FVector(0, 0, 500.0f);
            FVector TraceEnd = HexCenter - FVector(0, 0, 1000.0f);

            if (World->LineTraceSingleByChannel(GroundHit, TraceStart, TraceEnd, ECC_Visibility, TraceParams))
            {
                HexCenter.Z = GroundHit.ImpactPoint.Z;
            }

            float Distance3D = FVector::Dist(CenterLocation, HexCenter);
            if (Distance3D > DetectionRadius) continue;

            float Intensity = (1.0f - (Distance3D / DetectionRadius)) * 100.0f;

            for (const FGameplayTag& Tag : EmittedFacts)
            {
                NavSubsystem->AddFactToHex(CurrentIndex, Tag.GetTagName(), Intensity);
            }
        }
    }

    // --- タグ名表示 ---
    FColor TextColor = FColor::White;
    FGameplayTag FirstTag = EmittedFacts.GetByIndex(0);

    if (AActor* VisualizerActor = UGameplayStatics::GetActorOfClass(World, ACUBEHexSpaceVisualizer::StaticClass()))
    {
        if (ACUBEHexSpaceVisualizer* Viz = Cast<ACUBEHexSpaceVisualizer>(VisualizerActor))
        {
            FString FactString = FirstTag.ToString();
            for (const auto& ColorPair : Viz->FactColorMap)
            {
                FString BaseTagString = ColorPair.Key.ToString();

                if (FactString == BaseTagString || FactString.StartsWith(BaseTagString + TEXT(".")))
                {
                    TextColor = ColorPair.Value;
                    break;
                }
            }
        }
    }

    DrawDebugString(World, CenterLocation + FVector(0, 0, 100), FirstTag.ToString(), nullptr, TextColor, 99999.0f, true, 1.5f);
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