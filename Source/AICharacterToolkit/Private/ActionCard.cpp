#include "ActionCard.h"
#include "Interface/CombatInterface.h"
#include "GameFramework/Actor.h"

// コンストラクタ: デフォルト値を設定
UActionCard::UActionCard()
{
    BaseScore = 0.5f;
    MaxRange = 300.0f;      // 3m
    CooldownTime = 5.0f;    // 5秒
    ActionBehavior = nullptr;
    MontageToPlay = nullptr;
    MovementPolicy = EMovementPolicy::None;
}

// [脳] スコア計算: 基本はBaseScoreを返すだけ
float UActionCard::CalculateScore(const FScoreContext& Context) const
{
    // ここに距離による減衰などの共通ロジックを入れてもOK
    return BaseScore / 100.0f;
}

// [体] 実行開始時: インターフェース経由で武器判定をONにする
void UActionCard::OnActivate(AActor* Owner, AActor* Target) const
{
    if (Owner && Owner->Implements<UCombatInterface>())
    {
        // Execute_関数名(対象オブジェクト, 引数...) の形式で呼び出します
        ICombatInterface::Execute_SetWeaponCollision(Owner, true);
    }
}

// [体] 実行中: デフォルトは何もしない
void UActionCard::OnTick(AActor* Owner, float DeltaTime) const
{
    // 必要に応じて共通の処理（スタミナ消費など）を書く
}

// [体] 終了時: 武器判定をOFFにする
void UActionCard::OnDeactivate(AActor* Owner) const
{
    if (Owner && Owner->Implements<UCombatInterface>())
    {
        ICombatInterface::Execute_SetWeaponCollision(Owner, false);
    }
}