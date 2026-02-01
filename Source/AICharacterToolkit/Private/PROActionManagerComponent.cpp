#include "PROActionManagerComponent.h"
#include "GameFramework/Character.h"
#include "PROWeaponDataAsset.h" // ここでインクルード

UPROActionManagerComponent::UPROActionManagerComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UPROActionManagerComponent::EquipWeapon(const UPROWeaponDataAsset* NewWeaponData)
{
    ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());
    if (!OwnerCharacter) return;

    // 1. 既存の武器があれば削除
    if (CurrentWeaponActor)
    {
        CurrentWeaponActor->Destroy();
        CurrentWeaponActor = nullptr;
    }

    // 古い武器タグをクリア
    ActiveTags.Reset();

    // 2. データがなければ「素手」として終了
    if (NewWeaponData == nullptr)
    {
        return;
    }

    // 3. 新しい武器Actorをスポーン
    if (NewWeaponData->WeaponActorClass)
    {
        FActorSpawnParameters SpawnParams;
        SpawnParams.Owner = OwnerCharacter;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        CurrentWeaponActor = GetWorld()->SpawnActor<AActor>(NewWeaponData->WeaponActorClass, SpawnParams);

        if (CurrentWeaponActor)
        {
            // メッシュにアタッチ
            CurrentWeaponActor->AttachToComponent(
                OwnerCharacter->GetMesh(),
                FAttachmentTransformRules::SnapToTargetNotIncludingScale,
                NewWeaponData->AttachSocketName
            );

            // 位置調整
            CurrentWeaponActor->SetActorRelativeTransform(NewWeaponData->RelativeTransform);
        }
    }

    // 4. 【最重要】タグを自分に付与（これでAIが「俺は剣を持っている」と気づく）
    ActiveTags.AppendTags(NewWeaponData->OwnedTags);
}