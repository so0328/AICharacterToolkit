#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "PROActionManagerComponent.generated.h"

// 前方宣言
class UPROWeaponDataAsset;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AICHARACTERTOOLKIT_API UPROActionManagerComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UPROActionManagerComponent();

    // 武器を装備するメイン関数
    UFUNCTION(BlueprintCallable, Category = "AI|Equipment")
        void EquipWeapon(const UPROWeaponDataAsset* NewWeaponData);

    // 現在持っている武器Actor
    UPROPERTY(BlueprintReadOnly, Category = "AI|State")
        AActor* CurrentWeaponActor;

    // 現在AIが認識している自分のタグ（武器タグ含む）
    UPROPERTY(BlueprintReadOnly, Category = "AI|State")
        FGameplayTagContainer ActiveTags;
};