#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "CUBEActionManagerComponent.generated.h"

class UCUBEWeaponDataAsset;

/*
 * C.U.B.E. キャラクターのアクション・装備状態を管理するコンポーネント
 * 武器のスポーン・アタッチ、および付随するタグ（AI認識用）の付与・解除を担う。
 */
UCLASS(ClassGroup = (CUBE), meta = (BlueprintSpawnableComponent))
class AICHARACTERTOOLKIT_API UCUBEActionManagerComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UCUBEActionManagerComponent();

    // --- Equipment Management ---

    // データアセットに基づき武器をスポーンし、体格データに合わせたソケットへアタッチする
    UFUNCTION(BlueprintCallable, Category = "CUBE|Equipment")
        void EquipWeapon(const UCUBEWeaponDataAsset* NewWeaponData);

    // --- State ---

    UPROPERTY(BlueprintReadOnly, Category = "CUBE|State")
        TObjectPtr<AActor> CurrentWeaponActor;

    // 現在AIが認識している自身の状態・特性タグ（武器由来のタグ等を含む）
    UPROPERTY(BlueprintReadOnly, Category = "CUBE|State")
        FGameplayTagContainer ActiveTags;
};