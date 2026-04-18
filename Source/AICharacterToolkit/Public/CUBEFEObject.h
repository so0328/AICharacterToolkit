#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CUBEFEObject.generated.h"

class UStaticMeshComponent;
class USphereComponent;
class UFactEmitterComponent;
class UCUBEFEObjectData;

/*
 * アフォーダンスを発信する静的オブジェクトの共通の器。
 * ツールで作成したDA（FEObjectData）をセットすることで、見た目と機能が動的に切り替わる。
 */
UCLASS()
class AICHARACTERTOOLKIT_API ACUBEFEObject : public AActor
{
    GENERATED_BODY()

public:
    ACUBEFEObject();

    // エディタ上でDAをセットした瞬間や、レベル配置時に呼ばれるフック
    virtual void OnConstruction(const FTransform& Transform) override;

    // --- コンポーネント群 ---

    // 見た目
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CUBE|Components")
        TObjectPtr<UStaticMeshComponent> MeshComponent;

    // 検知センサー
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CUBE|Components")
        TObjectPtr<USphereComponent> SphereComponent;

    // 今回作った純粋な送信機部品
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CUBE|Components")
        TObjectPtr<UFactEmitterComponent> FactEmitterComponent;

    // --- データスロット ---

    // ここに、ツールで量産したDA（設計図）をセットする
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Data")
        TObjectPtr<UCUBEFEObjectData> FEOData;
};