#include "CUBEActionCard.h"
#include "Interface/CombatInterface.h"
#include "GameFramework/Actor.h"

UCUBEActionCard::UCUBEActionCard()
{
    // 初期値を100点満点中の50点に設定
    BaseScorePercent = 50.0f;
    MaxRange = 300.0f;
    CooldownTime = 5.0f;
    MovementPolicy = ECUBEMovementPolicy::None;
}

/* * ---------------------------------------------------------
 * 思考 (Brain)
 * ---------------------------------------------------------
 */
float UCUBEActionCard::GetNormalizedBaseScore() const
{
    // 設定値を0.0〜1.0の範囲に安全に変換して返す
    return FMath::Clamp(BaseScorePercent / 100.0f, 0.0f, 1.0f);
}

float UCUBEActionCard::CalculateScore(const FCUBEScoreContext& Context) const
{
    // TODO: 今後、性格による個体差や距離減衰を加味する場合は、
    // ここで GetNormalizedBaseScore() に対して補正計算を行う
    return GetNormalizedBaseScore();
}

/* * ---------------------------------------------------------
 * 実行 (Body)
 * ---------------------------------------------------------
 */
void UCUBEActionCard::OnActivate(AActor* Owner, AActor* Target) const
{
    if (Owner && Owner->Implements<UCombatInterface>())
    {
        ICombatInterface::Execute_SetWeaponCollision(Owner, true);
    }
}

void UCUBEActionCard::OnTick(AActor* Owner, float DeltaTime) const
{
}

void UCUBEActionCard::OnDeactivate(AActor* Owner) const
{
    if (Owner && Owner->Implements<UCombatInterface>())
    {
        ICombatInterface::Execute_SetWeaponCollision(Owner, false);
    }
}