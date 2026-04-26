#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "CUBEActionDefinition.h"
#include "CUBEFactEmitterComponent.generated.h"

class USphereComponent;
class UCUBEActionManagerComponent;

/*
* AIに対してアクションを提供する送信機コンポーネント
* 器にアタッチされ，DAからのデータ流し込みを受けて駆動する
*/
UCLASS(ClassGroup = (CUBE), meta = (BlueprintSpawnableComponent))
class AICHARACTERTOOLKIT_API UFactEmitterComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFactEmitterComponent();

    //  --- 器から流し込まれるデータ ---

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CUBE|FE|State")
        float DetectionRadius;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CUBE|FE|State")
        FGameplayTagQuery FilterQuery;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CUBE|FE|State")
        TArray<TObjectPtr<UCUBEActionDefinition>> AffordanceActions;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CUBE|FE|State")
        FGameplayTagContainer EmittedFacts;

    // --- 初期化・起動 ---

    UFUNCTION(BlueprintCallable, Category = "CUBE|FE")
        void InitializeEmitter(float InRadius, const FGameplayTagQuery& InQuery, const TArray<UCUBEActionDefinition*>& InActions, const FGameplayTagContainer& InFacts, USphereComponent* InSphereComp);

protected:
    UPROPERTY(Transient)
        TObjectPtr<USphereComponent> TriggerSphere;

    virtual void BeginPlay() override;

    // 侵入・退出イベント
    UFUNCTION()
        void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
        void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};