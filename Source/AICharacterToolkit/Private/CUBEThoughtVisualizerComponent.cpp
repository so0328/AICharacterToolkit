#include "CUBEThoughtVisualizerComponent.h"
#include "CUBECharacter.h"

UCUBEThoughtVisualizerComponent::UCUBEThoughtVisualizerComponent()
{
    // UI更新のトリガーはデリゲート駆動で行うため、Tick処理は無効化して負荷を軽減
    PrimaryComponentTick.bCanEverTick = false;
}

void UCUBEThoughtVisualizerComponent::BeginPlay()
{
    Super::BeginPlay();

    // オーナーであるCUBECharacterの思考更新デリゲートにバインド
    if (ACUBECharacter* OwnerCharacter = Cast<ACUBECharacter>(GetOwner()))
    {
        OwnerCharacter->OnThoughtUpdated.AddDynamic(this, &UCUBEThoughtVisualizerComponent::OnThoughtUpdatedReceived);
    }
}

void UCUBEThoughtVisualizerComponent::OnThoughtUpdatedReceived()
{
    // 最新の思考データを取得してBP（UI）側へ転送
    if (ACUBECharacter* OwnerCharacter = Cast<ACUBECharacter>(GetOwner()))
    {
        ReceiveThoughtLogs(OwnerCharacter->CurrentThoughtLogs);
    }
}