#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CUBEHexTypes.h"
#include "CUBEFactScapeWidget.generated.h"

/**
*   Hex空間観測ツール用2D描画と操作ロジック
*/
UCLASS()
class AICHARACTERTOOLKIT_API UCUBEFactScapeWidget :public UUserWidget
{
    GENERATED_BODY()

public:
    // GlobalHexSizeを受け取る
    UFUNCTION(BlueprintCallable, Category = "CUBE|FactScape")
        void SetHexSize(float InHexSize);

    // 最新のFactデータを受け取り再描画する
    UFUNCTION(BlueprintCallable, Category = "CUBE|FactScape")
        void UpdateFactData(const TArray<FCUBEHexCellData>& InActiveCells);

    // 起動時に移動可能領域データを受け取り再描画する
    UFUNCTION(BlueprintCallable, Category = "CUBE|FactScape")
        void UpdateNavigableData(const TArray<FCUBEHexIndex>& InNavigableCells);

    // プレイ中の世界からHexNavigatorSubsystemを取得する
    UFUNCTION(BlueprintPure, Category = "CUBE|FactScape")
        static class UCUBEHexNavigatorSubsystem* GetPIESubsystem();

protected:
    virtual int32 NativePaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;

    virtual FReply NativeOnMouseWheel(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
    virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
    virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
    virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

private:
    TArray<FCUBEHexCellData> ActiveCells;
    TArray<FCUBEHexIndex> NavigableCells;

    float HexSize = 50.0f;

    // 視点操作用
    float ZoomScale = 0.45f;
    FVector2D PanOffset = FVector2D::ZeroVector;

    // HexインデックスからUIキャンバス上の中心ピクセル座標を計算する
    FVector2D CalculateHexCenterOnScreen(const FCUBEHexIndex& HexIndex, const FVector2D CanvasCenter) const;
};