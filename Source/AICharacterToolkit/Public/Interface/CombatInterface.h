#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CombatInterface.generated.h"

// リフレクション用クラス
UINTERFACE(MinimalAPI, BlueprintType)
class UCombatInterface : public UInterface
{
    GENERATED_BODY()
};

/**
 * C.U.B.E. 戦闘システム用インターフェース
 * 武器の当たり判定や戦闘状態の切り替えなど、具体的なActorの実装に依存しない操作を定義します。
 */
class AICHARACTERTOOLKIT_API ICombatInterface
{
    GENERATED_BODY()

public:
    /**
     * 武器や攻撃の当たり判定を制御する
     * @param bEnable true=判定ON, false=判定OFF
     */
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "C.U.B.E.|Combat")
        void SetWeaponCollision(bool bEnable);
};