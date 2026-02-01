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
        // ログ2：コントローラーを持っている
        FString ControllerName = Controller->GetName();
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("Debug:Controller -> %s"), *ControllerName));
    }
    else
    {
        // ログ3：コントローラーを持っていない（なら強制的に作る！）
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Debug: NO Controller! Trying to spawn..."));

        SpawnDefaultController(); // 強制生成
    }

    // デフォルト武器を装備
    if (ActionManager && DefalultWeapon)
    {
        ActionManager->EquipWeapon(DefalultWeapon);
    }
}