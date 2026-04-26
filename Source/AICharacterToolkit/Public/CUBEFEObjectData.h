#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "CUBEActionDefinition.h"
#include "CUBEFEObjectData.generated.h"

class UStaticMesh;

/*
*   Fact Emitter Objectの設計図となるデータアセット
*   ツールで作成・保存し，レベル上の空の器にセットする
*/
UCLASS(BlueprintType)
class AICHARACTERTOOLKIT_API UCUBEFEObjectData : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    // --- FEO固有の設定 ---
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CUBE|FEO|Visual")
        TObjectPtr<UStaticMesh> Mesh;

    // --- FEComponentへ流し込む設定 ---

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CUBE|FEO|Sensor")
        float DetectionRadius = 300.0f;

    // 誰に配るかを決定するための条件
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CUBE|FEO|Condition")
        FGameplayTagQuery FilterQuery;

    // 条件を満たした対象に配るアクションの参照リスト
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CUBE|FEO|Affordance");
    TArray<TObjectPtr<UCUBEActionDefinition>> AffordanceActions;

    // 空間に発信する事実のリスト
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CUBE|FEO|Facts")
        FGameplayTagContainer EmittedFacts;

    // 中心部での最大強度
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CUBE|FEO|Facts")
        float BasaIntensity = 100.0f;
};