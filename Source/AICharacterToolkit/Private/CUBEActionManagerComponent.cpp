#include "CUBEActionManagerComponent.h"
#include "CUBECharacter.h"
#include "CUBECharacterData.h"
#include "CUBEBodyTypeDataAsset.h"
#include "CUBEEquipmentDataAsset.h"
#include "GameFramework/Character.h"

UCUBEActionManagerComponent::UCUBEActionManagerComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    CurrentWeaponActor = nullptr;
    CurrentEquipmentData = nullptr;
    CurrentActiveAction = nullptr;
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
    if (CurrentWeaponActor)
    {
        CurrentWeaponActor->Destroy();
        CurrentWeaponActor = nullptr;
    }
    ActiveTags.Reset();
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

        CurrentWeaponActor = GetWorld()->SpawnActor<AActor>(NewEquipmentData->EquipmentActorClass, SpawnParams);

        if (CurrentWeaponActor)
        {
            CurrentWeaponActor->AttachToComponent(
                OwnerCharacter->GetMesh(),
                FAttachmentTransformRules::SnapToTargetNotIncludingScale,
                TargetSocketName
            );

            CurrentWeaponActor->SetActorRelativeTransform(NewEquipmentData->RelativeTransform);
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
    ActiveActionDeck.Reset();

    ACUBECharacter* OwnerCharacter = Cast<ACUBECharacter>(GetOwner());
    if (!OwnerCharacter)
    {
        return;
    }

    // 基本手札の読み込みと追加
    if (OwnerCharacter->CharacterData)
    {
        ActiveActionDeck.Append(OwnerCharacter->CharacterData->InnateActions);
    }

    // 拡張手札の読み込みと追加
    if (CurrentEquipmentData)
    {
        ActiveActionDeck.Append(CurrentEquipmentData->GrantedActions);
    }
}