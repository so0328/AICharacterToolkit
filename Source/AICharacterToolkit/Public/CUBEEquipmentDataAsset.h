#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "CUBEEquipmentDataAsset.generated.h"

class UTexture2D;
class AActor;
class UCUBEActionDefinition;

/*
 * キャラクターが装備する武器・アイテムの定義データ
 * UI表示情報、スポーンする実体（Actor）クラスに加え、
 * AIの意思決定や行動条件に影響を与えるタグ（GameplayTag）を保持する。
 */
UCLASS(BlueprintType)
class AICHARACTERTOOLKIT_API UCUBEEquipmentDataAsset : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    // --- UI・表示情報 ---

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CUBE|Equipment|UI")
        FText DisplayName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CUBE|Equipment|UI")
        TObjectPtr<UTexture2D> Icon;

    // --- 実体（Actor）とアタッチ設定 ---

    // 実際にワールドへスポーンさせる武器のBlueprintクラス
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CUBE|Equipment|Spawn")
        TSubclassOf<AActor> EquipmentActorClass;

    // 装備先の論理部位名（デフォルト: "MainHand"）
    // ※ UCUBEBodyTypeDataAsset の AttachmentMap と照合され、最終的なボーン/ソケット名が解決される
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CUBE|Equipment|Spawn")
        FName AttachPointName = FName("MainHand");

    // --- 武器の当たり判定用ソケット ---
    /*
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Trace")
        FName TraceBaseSocketName = TEXT("Base");

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|Trace")
        FName TraceTipSocketName = TEXT("Tip");*/

    // アタッチ時のトランスフォーム微調整用
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CUBE|Equipment|Spawn")
        FTransform RelativeTransform;

    // --- AI制御・認識用データ ---

    // この装備を身に着けた際に，キャラクター（AI）へ付与される特性タグ
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CUBE|Equipment|Tags")
        FGameplayTagContainer OwnedTags;

    // 拡張手札
    // この装備を身に着けた際に，AIの思考リストに動的に追加されるアクション
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CUBE|Equipment|Actions")
        TArray<TObjectPtr<UCUBEActionDefinition>> EquipmentActions;
};