#include "CUBEActionManagerComponent.h"
#include "CUBECharacter.h"
#include "CUBECharacterData.h"
#include "CUBEBodyTypeDataAsset.h"
#include "CUBEEquipmentDataAsset.h"
#include "CUBEStateChangeSubsystem.h"
#include "GameFramework/Character.h"
#include "Components/ShapeComponent.h"

UCUBEActionManagerComponent::UCUBEActionManagerComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    CurrentEquipmentActor = nullptr;
    CurrentEquipmentData = nullptr;
}

/* * ---------------------------------------------------------
 * 装備管理
 * ---------------------------------------------------------
 */
void UCUBEActionManagerComponent::EquipWeapon(const UCUBEEquipmentDataAsset* NewEquipmentData)
{
    // CUBECharacterとして取得し、DataAssetへのアクセスを確保する
    ACUBECharacter* OwnerCharacter = Cast<ACUBECharacter>(GetOwner());
    if (!OwnerCharacter)
    {
        return;
    }

    // 既存武器の破棄と状態の初期化
    if (CurrentEquipmentActor)
    {
        CurrentEquipmentActor->Destroy();
        CurrentEquipmentActor = nullptr;
    }
    ActiveTags.Reset();

    if (OwnerCharacter->CharacterData)
    {
        ActiveTags.AppendTags(OwnerCharacter->CharacterData->BasicTags);
    }

    CurrentEquipmentData = nullptr;

    // データがなければ「素手」扱いとし，手札だけ更新して終了
    if (!NewEquipmentData)
    {
        UpdateActiveDeck();
        return;
    }

    // 拡張手札展開のためにデータを保持
    CurrentEquipmentData = NewEquipmentData;

    // ソケット名の動的解決 (Data-Driven Attachment)
    FName TargetSocketName = NewEquipmentData->AttachPointName;

    if (OwnerCharacter->CharacterData && OwnerCharacter->CharacterData->BodyType)
    {
        const TMap<FString, FName>& AttachMap = OwnerCharacter->CharacterData->BodyType->AttachmentMap;
        FString LogicalPointName = TargetSocketName.ToString();

        if (const FName* ResolvedName = AttachMap.Find(LogicalPointName))
        {
            TargetSocketName = *ResolvedName;
        }
    }

    // 装備品のスポーンとアタッチ
    if (NewEquipmentData->EquipmentActorClass)
    {
        FActorSpawnParameters SpawnParams;
        SpawnParams.Owner = OwnerCharacter;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        CurrentEquipmentActor = GetWorld()->SpawnActor<AActor>(NewEquipmentData->EquipmentActorClass, SpawnParams);

        if (CurrentEquipmentActor)
        {
            CurrentEquipmentActor->AttachToComponent(
                OwnerCharacter->GetMesh(),
                FAttachmentTransformRules::SnapToTargetNotIncludingScale,
                TargetSocketName
            );

            CurrentEquipmentActor->SetActorRelativeTransform(NewEquipmentData->RelativeTransform);

            TArray<UShapeComponent*> ShapeComps;
            CurrentEquipmentActor->GetComponents<UShapeComponent>(ShapeComps);

            for (UShapeComponent* Shape : ShapeComps)
            {
                if (Shape && Shape->ComponentHasTag(FName("WeaponCollision")))
                {
                    Shape->OnComponentBeginOverlap.AddDynamic(this, &UCUBEActionManagerComponent::OnWeaponOverlap);
                    Shape->SetCollisionEnabled(ECollisionEnabled::NoCollision);
                }
            }
        }
    }

    // AI認識用タグの更新
    ActiveTags.AppendTags(NewEquipmentData->OwnedTags);

    // 手札の最新化処理を呼び出す
    UpdateActiveDeck();
}

/* * ---------------------------------------------------------
 * アクション手札管理
 * ---------------------------------------------------------
 */
void UCUBEActionManagerComponent::UpdateActiveDeck()
{
    // 現在の手札リストを初期化する
    // ActiveActionDeck.Reset();

    ACUBECharacter* OwnerCharacter = Cast<ACUBECharacter>(GetOwner());
    if (!OwnerCharacter)
    {
        return;
    }

    // 基本・装備アクションのみを配列から削除し，FEアクションの手札は残す
    ActiveActionDeck.RemoveAll([](const FCUBEActionContext& Context) {
        return Context.SourceType == ECUBEActionSource::Innate || Context.SourceType == ECUBEActionSource::Equipment;
    });

    // 基本アクションのContextを作成して追加
    if (OwnerCharacter->CharacterData)
    {
        for (const UCUBEActionDefinition* Def : OwnerCharacter->CharacterData->InnateActions)
        {
            if (Def)
            {
                FCUBEActionContext NewContext;
                NewContext.Definition = Def;
                NewContext.OwnerActor = OwnerCharacter;
                NewContext.SourceType = ECUBEActionSource::Innate;
                ActiveActionDeck.Add(NewContext);
            }
        }
    }

    // 拡張アクションのContextを作成して追加
    if (CurrentEquipmentData)
    {
        for (const UCUBEActionDefinition* Def : CurrentEquipmentData->EquipmentActions)
        {
            if (Def)
            {
                FCUBEActionContext NewContext;
                NewContext.Definition = Def;
                NewContext.OwnerActor = OwnerCharacter;
                NewContext.SourceType = ECUBEActionSource::Equipment;
                ActiveActionDeck.Add(NewContext);

                OnActionDeckUpdated.Broadcast();
            }
        }
    }
}

void UCUBEActionManagerComponent::CleanUpExpiredActions()
{
    float CurrentTime = GetWorld()->GetTimeSeconds();

    // 有効期限が切れているものを削除
    ActiveActionDeck.RemoveAll([CurrentTime](const FCUBEActionContext& Context) {
        return Context.ExpirationTime > 0.0f && CurrentTime > Context.ExpirationTime;
    });
}

void UCUBEActionManagerComponent::AddOrUpdateAction(const UCUBEActionDefinition* ActionDef, ECUBEActionSource SourceType, float Lifespan, AActor* TargetActor, FVector TargetLocation)
{
    if (!ActionDef) return;

    float CurrentTime = GetWorld()->GetTimeSeconds();
    float NewExpiration = (Lifespan > 0.0f) ? (CurrentTime + Lifespan) : 0.0f;

    // 重複チェック
    for (FCUBEActionContext& Context : ActiveActionDeck)
    {
        if (Context.Definition == ActionDef && Context.SourceType == SourceType)
        {
            // すでに持っている場合は、寿命とターゲット情報だけを最新に上書き（延長）する
            Context.ExpirationTime = NewExpiration;
            Context.TargetActor = TargetActor;
            Context.TargetLocation = TargetLocation;
            return;
        }
    }

    // 新規追加
    FCUBEActionContext NewContext;
    NewContext.Definition = ActionDef;
    NewContext.OwnerActor = GetOwner();
    NewContext.TargetActor = TargetActor;
    NewContext.TargetLocation = TargetLocation;
    NewContext.SourceType = SourceType;
    NewContext.ExpirationTime = NewExpiration;

    ActiveActionDeck.Add(NewContext);

    OnActionDeckUpdated.Broadcast();
}

void UCUBEActionManagerComponent::ConsumeAction(const UCUBEActionDefinition* ActionDefToConsume)
{
    if (!ActionDefToConsume) return;

    // 基本アクション(Innate)，装備アクション(Equipment)は破棄しない
    ActiveActionDeck.RemoveAll([&](const FCUBEActionContext& Context) {
        return Context.Definition == ActionDefToConsume &&
                Context.SourceType != ECUBEActionSource::Innate &&
                Context.SourceType != ECUBEActionSource::Equipment;
    });

    if (CurrentActiveAction.Definition == ActionDefToConsume)
    {
        CurrentActiveAction = FCUBEActionContext();
    }

    OnActionDeckUpdated.Broadcast();
}

void UCUBEActionManagerComponent::OnWeaponOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!OtherActor || OtherActor == GetOwner() || !CurrentActiveAction.Definition) return;

    if (CurrentActionHitTargets.Contains(OtherActor)) return;

    CurrentActionHitTargets.Add(OtherActor);

    if (UWorld* World = GetWorld())
    {
        if (UCUBEStateChangeSubsystem* StateEngine = World->GetSubsystem<UCUBEStateChangeSubsystem>())
        {
            FHitResult AdjustedHit = SweepResult;

            AdjustedHit.ImpactPoint = OtherActor->GetActorLocation();

            StateEngine->ReceiveActionHit(AdjustedHit, GetOwner(), CurrentActiveAction.Definition);
        }
    }
}

/* * ---------------------------------------------------------
 * アニメーションモンタージュ検索
 * ---------------------------------------------------------
 */
UAnimMontage* UCUBEActionManagerComponent::GetMontageFromDictionary(const FGameplayTagContainer& SearchTags) const
{
    ACUBECharacter* OwnerCharacter = Cast<ACUBECharacter>(GetOwner());
    if (!OwnerCharacter || !OwnerCharacter->CharacterData || !OwnerCharacter->CharacterData->BodyType)
    {
        return nullptr;
    }

    const UCUBEBodyTypeDataAsset* BodyType = OwnerCharacter->CharacterData->BodyType;

    for (const FGameplayTag& Tag : SearchTags)
    {
        if (BodyType->AnimationDictionary.Contains(Tag))
        {
            return BodyType->AnimationDictionary[Tag];
        }
    }

    return nullptr;
}