#include "CUBEActionManagerComponent.h"
#include "CUBECharacter.h"
#include "CUBECharacterData.h"
#include "CUBEBodyTypeDataAsset.h"
#include "CUBEWeaponDataAsset.h"
#include "GameFramework/Character.h"

UCUBEActionManagerComponent::UCUBEActionManagerComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    CurrentWeaponActor = nullptr;
}

/* * ---------------------------------------------------------
 * 装備管理
 * ---------------------------------------------------------
 */
void UCUBEActionManagerComponent::EquipWeapon(const UCUBEWeaponDataAsset* NewWeaponData)
{
    // CUBECharacterとして取得し、DataAssetへのアクセスを確保する
    ACUBECharacter* OwnerCharacter = Cast<ACUBECharacter>(GetOwner());
    if (!OwnerCharacter)
    {
        return;
    }

    // 1. 既存武器の破棄と状態の初期化
    if (CurrentWeaponActor)
    {
        CurrentWeaponActor->Destroy();
        CurrentWeaponActor = nullptr;
    }
    ActiveTags.Reset();

    // 2. データがなければ「素手」として終了
    if (!NewWeaponData)
    {
        return;
    }

    // 3. ソケット名の動的解決 (Data-Driven Attachment)
    FName TargetSocketName = NewWeaponData->AttachPointName;

    // 体格データが存在する場合、論理部位名（例: "MainHand"）から実際のボーン名（例: "hand_r"）を引く
    if (OwnerCharacter->CharacterData && OwnerCharacter->CharacterData->BodyType)
    {
        const TMap<FString, FName>& AttachMap = OwnerCharacter->CharacterData->BodyType->AttachmentMap;
        FString LogicalPointName = TargetSocketName.ToString();

        if (const FName* ResolvedName = AttachMap.Find(LogicalPointName))
        {
            TargetSocketName = *ResolvedName;
        }
    }

    // 4. 武器のスポーンとアタッチ
    if (NewWeaponData->WeaponActorClass)
    {
        FActorSpawnParameters SpawnParams;
        SpawnParams.Owner = OwnerCharacter;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        CurrentWeaponActor = GetWorld()->SpawnActor<AActor>(NewWeaponData->WeaponActorClass, SpawnParams);

        if (CurrentWeaponActor)
        {
            CurrentWeaponActor->AttachToComponent(
                OwnerCharacter->GetMesh(),
                FAttachmentTransformRules::SnapToTargetNotIncludingScale,
                TargetSocketName
            );

            CurrentWeaponActor->SetActorRelativeTransform(NewWeaponData->RelativeTransform);
        }
    }

    // 5. AI認識用タグの更新
    ActiveTags.AppendTags(NewWeaponData->OwnedTags);
}