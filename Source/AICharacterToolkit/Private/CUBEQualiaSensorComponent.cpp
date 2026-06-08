#include "CUBEQualiaSensorComponent.h"
#include "Components/SphereComponent.h"
#include "CUBECharacter.h"
#include "CUBECharacterData.h"
#include "CUBEAIController.h"
#include "GameFramework/Actor.h"
#include "Kismet/KismetMathLibrary.h"
#include "Engine/World.h"

#include "DrawDebugHelpers.h"
#include "TimerManager.h"

UCUBEQualiaSensorComponent::UCUBEQualiaSensorComponent()
{
    PrimaryComponentTick.bCanEverTick = false;

    // 物理的な器を生成する
    VisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("VisionSphere"));

    // コリジョンの基本設定
    VisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    VisionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
    // 他のキャラクターが範囲に入ったら反応する設定
    VisionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    // イベントのバインド
    // Sphereに何かがOverlapしたらOnVisionOverlapBegin を実行
    VisionSphere->OnComponentBeginOverlap.AddDynamic(this, &UCUBEQualiaSensorComponent::OnVisionOverlapBegin);
}

void UCUBEQualiaSensorComponent::BeginPlay()
{
    Super::BeginPlay();

    CachedOwnerCharacter = Cast<ACUBECharacter>(GetOwner());
    if (CachedOwnerCharacter)
    {
        if (VisionSphere)
        {
            VisionSphere->AttachToComponent(CachedOwnerCharacter->GetRootComponent(), FAttachmentTransformRules::SnapToTargetNotIncludingScale);
        }

        CachedDA = CachedOwnerCharacter->CharacterData;

        if (CachedDA && VisionSphere)
        {
            VisionSphere->SetSphereRadius(CachedDA->VisionRadius);
        }
    }

    if (bShowDebugVision)
    {
        GetWorld()->GetTimerManager().SetTimer(
            DebugDrawTimerHandle,
            this,
            &UCUBEQualiaSensorComponent::DrawDebugVision,
            0.1f,
            true
        );
    }
}

void UCUBEQualiaSensorComponent::OnVisionOverlapBegin(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (OtherActor && OtherActor != GetOwner())
    {
        GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("QualiaSensor: %s を検知！"), *OtherActor->GetName()));
    }

    if (!OtherActor || OtherActor == GetOwner() || !CachedOwnerCharacter || !CachedDA) return;

    ACUBEAIController* AIController = Cast<ACUBEAIController>(CachedOwnerCharacter->GetController());
    if (!AIController) return;

    // --- 位置関係の計算 ---

    const FVector MyLoc = CachedOwnerCharacter->GetActorLocation();
    const FVector TargetLoc = OtherActor->GetActorLocation();
    const FVector DirToTarget = (TargetLoc - MyLoc).GetSafeNormal();
    const float Distance = FVector::Dist(MyLoc, TargetLoc);

    bool bIsVisible = false;

    // --- 視界の判定 ---

    // 周辺視野
    if (Distance <= CachedDA->PeripheralRadius)
    {
        bIsVisible = true;
    }
    // 視野角チェック
    else
    {
        const float Dot = FVector::DotProduct(CachedOwnerCharacter->GetActorForwardVector(), DirToTarget);
        const float CosHalfAngle = FMath::Cos(FMath::DegreesToRadians(CachedDA->VisionHalfAngle));

        if (Dot >= CosHalfAngle)
        {
            // 遮蔽チェック
            FHitResult HitResult;
            FCollisionQueryParams QueryParams;
            QueryParams.AddIgnoredActor(GetOwner());

            bool bBlocked = GetWorld()->LineTraceSingleByChannel(HitResult, MyLoc, TargetLoc, ECC_Visibility, QueryParams);

            if (!bBlocked || HitResult.GetActor() == OtherActor)
            {
                bIsVisible = true;
            }
        }
    }

    // --- 翻訳と記憶の更新 ---

    if (bIsVisible)
    {
        // 対象のタグを取得
        FGameplayTagContainer TargetTags;
        if (ACUBECharacter* TargetCharacter = Cast<ACUBECharacter>(OtherActor))
        {
            if (TargetCharacter->CharacterData)
            {
                TargetTags = TargetCharacter->CharacterData->BasicTags;
            }
        }

        // 翻訳辞書で意味に変換
        for (const FGameplayTag& Tag : TargetTags)
        {
            if (const FGameplayTag* MeaningTag = CachedDA->PerceptionMap.Find(Tag))
            {
                // 記憶レコードの構築
                FCUBEMemoryRecord NewRecord;
                NewRecord.TargetActor = OtherActor;
                NewRecord.LastKnownLocation = TargetLoc;
                NewRecord.ExpirationTime = GetWorld()->GetTimeSeconds() + 5.0f;

                /*
                // ControllerのActiveMemoriesへ書き込み
                FCUBEMemoryRecordContainer& Container = AIController->ActiveMemories.FindOrAdd(*MeaningTag);

                // 既存の記憶があれば更新，なければ追加
                int32 Index = Container.Records.IndexOfByKey(NewRecord);
                if (Index != INDEX_NONE)
                {
                    Container.Records[Index] = NewRecord;
                }
                else
                {
                    Container.Records.Add(NewRecord);
                }*/
                AIController->AddOrUpdateMemory(*MeaningTag, NewRecord);

                // 動作確認
                if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("Qualia: %s は '%s' だと認識した"), *OtherActor->GetName(), *MeaningTag->ToString()));
            }
        }
    }
}

void UCUBEQualiaSensorComponent::DrawDebugVision()
{
    if (!CachedOwnerCharacter || !CachedDA) return;

    FVector EyeLoc = CachedOwnerCharacter->GetActorLocation() + FVector(0.0f, 0.0f, 60.0f);
    FVector EyeDir = CachedOwnerCharacter->GetActorForwardVector();

    // 視界の距離と角度
    float VisionDist = CachedDA->VisionRadius;
    float HorizontalHalfAngleRad = FMath::DegreesToRadians(CachedDA->VisionHalfAngle);
    float VerticalHalfAngleRad = FMath::DegreesToRadians(2.0f);

    // 扇形を描画する
    DrawDebugCone(
        GetWorld(),
        EyeLoc,         // 頂点
        EyeDir,         // 方向
        VisionDist,     // 長さ
        HorizontalHalfAngleRad,   // 横の広がり
        VerticalHalfAngleRad,   // 縦の広がり
        16,             // 円錐の滑らかさ（分割数）
        FColor::Yellow, // 色
        false,          // 永続表示するか？
        0.15f,          // 表示時間
        0,              // 描画の優先度
        2.0f            // 線の太さ
    );
}