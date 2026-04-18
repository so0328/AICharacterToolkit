#include "CUBEVirtualEmulatorComponent.h"

UCUBEVirtualEmulatorComponent::UCUBEVirtualEmulatorComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

/* * ---------------------------------------------------------
 * エミュレーター制御
 * ---------------------------------------------------------
 */
void UCUBEVirtualEmulatorComponent::SetScoreOverride(FName ActionName, bool bInIsActive, float InScore)
{
    // 指定されたアクションのデータを取得、なければ新規作成して上書き設定を適用
    FCUBEScoreOverrideData& Data = ScoreOverrides.FindOrAdd(ActionName);

    Data.bIsActive = bInIsActive;
    Data.OverrideScore = InScore; // UI側で0.0〜1.0に正規化された値が渡される想定
}

/* * ---------------------------------------------------------
 * UIへのデータ提供
 * ---------------------------------------------------------
 */
TArray<UCUBEActionDefinition*> UCUBEVirtualEmulatorComponent::GetCurrentAvailableActions() const
{
    TArray<UCUBEActionDefinition*> AvailableActions;

    if (AActor* OwnerActor = GetOwner())
    {
        if (UCUBEActionManagerComponent* ActionManager = OwnerActor->FindComponentByClass<UCUBEActionManagerComponent>())
        {
            // ActionManagerのデッキからActionDefinitionだけを抽出する
            for (const FCUBEActionContext& Context : ActionManager->ActiveActionDeck)
            {
                if (Context.Definition)
                {
                    AvailableActions.Add(const_cast<UCUBEActionDefinition*>(Context.Definition.Get()));
                }
            }
        }
    }

    return AvailableActions;
}