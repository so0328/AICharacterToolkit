#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CUBEQualiaSensorComponent.generated.h"

class USphereComponent;
class ACUBECharacter;
class UCUBECharacterData;

/*
*   環境知覚機構
*   キャラクターが環境から受け取った事実を意味に翻訳するコンポーネント
*/
UCLASS(ClassGroup=(CUBE), meta=(BlueprintSpawnableComponent))
class AICHARACTERTOOLKIT_API UCUBEQualiaSensorComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UCUBEQualiaSensorComponent();

protected:
    virtual void BeginPlay() override;

public:
    // 検知範囲
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CUBE|Sensor")
        TObjectPtr<USphereComponent> VisionSphere;

    // デバッグ用：視界を描画するかどうか
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Debug")
        bool bShowDebugVision = false;

    UFUNCTION()
        void OnVisionOverlapBegin(
            UPrimitiveComponent* OverlappedComponent,
            AActor* OtherActor,
            UPrimitiveComponent* OtherComp,
            int32 OtherBodyIndex,
            bool bFromSweep,
            const FHitResult& SweepResult);

private:
    UPROPERTY()
        TObjectPtr<ACUBECharacter> CachedOwnerCharacter;

    UPROPERTY()
        TObjectPtr<UCUBECharacterData> CachedDA;

    // デバッグ用：描画タイマー
    FTimerHandle DebugDrawTimerHandle;

    // デバッグ用：描画関数
    void DrawDebugVision();
};