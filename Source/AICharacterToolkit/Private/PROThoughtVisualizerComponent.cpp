#include "PROThoughtVisualizerComponent.h"
#include "PROCharacter.h"

UPROThoughtVisualizerComponent::UPROThoughtVisualizerComponent()
{
    // デリゲートの通知だけで動くため，毎フレームのTick処理は不要
    PrimaryComponentTick.bCanEverTick = false;
}

void UPROThoughtVisualizerComponent::BeginPlay()
{
    Super::BeginPlay();

    // 1. このコンポーネントが装着されているキャラクターを取得
    APROCharacter* OwnerCharacter = Cast<APROCharacter>(GetOwner());
    if (OwnerCharacter)
    {
        // 2. キャラクターの放送局（デリゲート）に、自分のアンテナを接続（Bind）する
        OwnerCharacter->OnThoughtUpdated.AddDynamic(this, &UPROThoughtVisualizerComponent::OnThoughtUpdatedReceived);
    }
}

void UPROThoughtVisualizerComponent::OnThoughtUpdatedReceived()
{
    // 3. 電波を受信したら、キャラクターの「結果置き場」から最新のデータを取得
    APROCharacter* OwnerCharacter = Cast<APROCharacter>(GetOwner());
    if (OwnerCharacter)
    {
        // 4. 取得したデータを、Blueprint（UI）側へ渡す
        ReceiveThoughtLogs(OwnerCharacter->CurrentThoughtLogs);
    }
}
