#include "PROCharacter.h"
#include "PROAIController.h"
#include "Engine/Engine.h"

APROCharacter::APROCharacter()
{
    ActionManager = CreateDefaultSubobject<UPROActionManagerComponent>(TEXT("ActionManager"));
}

void APROCharacter::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);
    
}

void APROCharacter::BeginPlay()
{
    // Super::BeginPlay() は必ず最初に呼ぶ
    Super::BeginPlay();

    

    // コントローラーのチェック
    if (Controller)
    {
        // コントローラーを持っている
        FString ControllerName = Controller->GetName();
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("Debug:Controller -> %s"), *ControllerName));
    }
    else
    {
        // コントローラーを持っていない
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Debug: NO Controller! Trying to spawn..."));

        SpawnDefaultController(); // 強制生成
    }

    // デフォルト武器を装備
    if (ActionManager && DefaultWeapon)
    {
        ActionManager->EquipWeapon(DefaultWeapon);
    }
}