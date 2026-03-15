#include "PROCharacter.h"
#include "PROAIController.h"
#include "PROThoughtLoggerSubsystem.h"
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

// 思考結果を更新して電波を飛ばす関数
void APROCharacter::UpdateThoughtLogs(const TArray<FThoughtLogData>& NewLogs)
{
    // 結果置き場を最新のデータで上書き
    CurrentThoughtLogs = NewLogs;

    // データが更新されたと周囲に電波を飛ばす
    OnThoughtUpdated.Broadcast();

    // Subsystemにログを提出する
    if (UWorld* World = GetWorld())
    {
        if (UPROThoughtLoggerSubsystem* Logger = World->GetSubsystem<UPROThoughtLoggerSubsystem>())
        {
            // 固有ID（内部名）
            FString CharID = GetName();

            // 表示名
            FString DispName = CharacterDisplayName;

            if (DispName.IsEmpty())
            {
#if WITH_EDITOR
                // エディタ実行中なら，アウトライナーに表示されている名前を取得
                DispName = GetActorLabel();
#else
                // システム内部名を取得
                DispName = CharID;

#endif
            }

            Logger->RecordThoughtLog(CharID, DispName, NewLogs);
        }
    }
}