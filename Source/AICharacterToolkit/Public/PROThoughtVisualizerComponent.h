#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PROCharacter.h"
#include "PROThoughtVisualizerComponent.generated.h"

UCLASS(Blueprintable, ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AICHARACTERTOOLKIT_API UPROThoughtVisualizerComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UPROThoughtVisualizerComponent();

protected:
    virtual void BeginPlay() override;

    // アンテナ：放送局から電波を受け取る関数
    UFUNCTION()
        void OnThoughtUpdatedReceived();

    // 翻訳機：受信したデータをBlueprint（UI）へ渡すイベント
    UFUNCTION(BlueprintImplementableEvent, Category = "AI|Thought")
        void ReceiveThoughtLogs(const TArray<FThoughtLogData>& ThoughtLogs);
};