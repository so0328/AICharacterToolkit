#include "Widget/CUBEFactScapeWidget.h"
#include "Rendering/DrawElements.h"
#include "Engine/Engine.h"
#include "CUBEHexUtility.h"
#include "CUBEHexNavigatorSubsystem.h"

void UCUBEFactScapeWidget::SetHexSize(float InHexSize)
{
    HexSize = InHexSize;
}

void UCUBEFactScapeWidget::UpdateFactData(const TArray<FCUBEHexCellData>& InActiveCells)
{
    ActiveCells = InActiveCells;
    Invalidate(EInvalidateWidgetReason::Paint);
}

void UCUBEFactScapeWidget::UpdateNavigableData(const TArray<FCUBEHexIndex>& InNavigableCells)
{
    NavigableCells = InNavigableCells;

    if (NavigableCells.Num() > 0)
    {
        // マップ全体の上下左右の端を記録する変数
        FVector2D MinBounds(MAX_flt, MAX_flt);
        FVector2D MaxBounds(-MAX_flt, -MAX_flt);

        // 全マスの座標を確認し、一番端の座標を更新していく
        for (const FCUBEHexIndex& Index : NavigableCells)
        {
            FVector WorldPos = UCUBEHexUtility::HexToWorld(Index, HexSize, 0.0f);

            float UI_X = WorldPos.Y;
            float UI_Y = -WorldPos.X;

            MinBounds.X = FMath::Min(MinBounds.X, UI_X);
            MinBounds.Y = FMath::Min(MinBounds.Y, UI_Y);
            MaxBounds.X = FMath::Max(MaxBounds.X, UI_X);
            MaxBounds.Y = FMath::Max(MaxBounds.Y, UI_Y);
        }

        // 全体の「本当の中心」を計算して、その分だけ相殺する（中央へ持ってくる）
        FVector2D MapCenter = (MinBounds + MaxBounds) * 0.5f;
        PanOffset = -MapCenter * ZoomScale;
    }

    Invalidate(EInvalidateWidgetReason::Paint);
}

FVector2D UCUBEFactScapeWidget::CalculateHexCenterOnScreen(const FCUBEHexIndex& HexIndex, const FVector2D CanvasCenter) const
{
    FVector WorldPos = UCUBEHexUtility::HexToWorld(HexIndex, HexSize, 0.0f);

    float UI_X = WorldPos.Y * ZoomScale;
    float UI_Y = -WorldPos.X * ZoomScale;

    return FVector2D(UI_X, UI_Y) + PanOffset + CanvasCenter;
}

int32 UCUBEFactScapeWidget::NativePaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
    // 親クラスの描画処理を呼ぶ
    int32 MaxLayerId = Super::NativePaint(Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled);

    static FSlateBrush HitTestBrush;
    FSlateDrawElement::MakeBox(
        OutDrawElements,
        MaxLayerId,
        AllottedGeometry.ToPaintGeometry(),
        &HitTestBrush,
        ESlateDrawEffect::None,
        FLinearColor(0.0f, 0.0f, 0.0f, 0.01f) // 透明度1%で当たり判定を生成
    );
    MaxLayerId++;

    // キャンバスの中心座標を取得
    FVector2D CanvasCenter = AllottedGeometry.GetLocalSize() * 0.5f;
    float ScaledHexSize = HexSize * ZoomScale;

    // 六角形の6つの頂点を計算する無名関数
    auto GetHexCorners = [ScaledHexSize](const FVector2D& Center) -> TArray<FVector2D>
    {
        TArray<FVector2D> Corners;
        Corners.Reserve(7); // 閉じた線にするため1つ多く確保
        for (int32 i = 0; i < 6; ++i)
        {
            float AngleDeg = 60.0f * i;
            float AngleRad = FMath::DegreesToRadians(AngleDeg);

            Corners.Add(FVector2D(
                Center.X + ScaledHexSize * FMath::Sin(AngleRad),
                Center.Y - ScaledHexSize * FMath::Cos(AngleRad)
            ));
        }
        FVector2D FirstCorner = Corners[0];
        Corners.Add(FirstCorner);
        return Corners;
    };

    // 1. 移動可能領域（背景）の描画
    FLinearColor NavigableColor(0.2f, 0.2f, 0.2f, 0.3f); // 半透明の暗いグレー
    for (const FCUBEHexIndex& Index : NavigableCells)
    {
        FVector2D Center = CalculateHexCenterOnScreen(Index, CanvasCenter);
        TArray<FVector2D> Corners = GetHexCorners(Center);

        // Slateの低レイヤーAPIで線を描画
        FSlateDrawElement::MakeLines(OutDrawElements, MaxLayerId, AllottedGeometry.ToPaintGeometry(), Corners, ESlateDrawEffect::None, NavigableColor, true, 1.0f);
    }

    // 重なりを防ぐためレイヤーIDを上げる
    MaxLayerId++;

    // 2. Factが存在するマスの描画
    for (const FCUBEHexCellData& Cell : ActiveCells)
    {
        // World座標からHexIndexを逆算し、画面上の位置を計算
        FCUBEHexIndex Index = UCUBEHexUtility::WorldToHex(Cell.CenterLocation, HexSize);
        FVector2D Center = CalculateHexCenterOnScreen(Index, CanvasCenter);
        TArray<FVector2D> Corners = GetHexCorners(Center);

        // そのマスで最も強度の高いFactを特定する
        float MaxIntensity = 0.0f;
        FName StrongestTag;
        for (const auto& FactPair : Cell.PresentFacts)
        {
            if (FactPair.Value > MaxIntensity)
            {
                MaxIntensity = FactPair.Value;
                StrongestTag = FactPair.Key;
            }
        }

        if (MaxIntensity > 0.0f)
        {
            // Utilityの関数を使ってタグ名から色を自動生成
            FLinearColor FactColor = UCUBEHexUtility::GenerateColorFromFactTag(StrongestTag);
            // 強度に応じてアルファ値（不透明度）を調整（例として最大値100を想定）
            FactColor.A = FMath::Clamp(MaxIntensity / 100.0f, 0.2f, 1.0f);

            // 背景より太い線（3.0f）で色付きのマスを描画
            FSlateDrawElement::MakeLines(OutDrawElements, MaxLayerId, AllottedGeometry.ToPaintGeometry(), Corners, ESlateDrawEffect::None, FactColor, true, 3.0f);
        }
    }

    return MaxLayerId;
}

FReply UCUBEFactScapeWidget::NativeOnMouseWheel(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    UE_LOG(LogTemp, Warning, TEXT("FactScape: NativeOnMouseWheel Reached. Delta: %f"), InMouseEvent.GetWheelDelta());

    // ホイールの回転量でズームイン・アウト（0.1倍〜5.0倍の範囲で制限）
    float ZoomDelta = InMouseEvent.GetWheelDelta() > 0 ? 1.1f : 0.9f;
    ZoomScale = FMath::Clamp(ZoomScale * ZoomDelta, 0.01f, 10.0f);

    // ズームした時に画面の中心座標がズレて飛んでいかないように補正
    PanOffset *= ZoomDelta;

    Invalidate(EInvalidateWidgetReason::Paint);
    return FReply::Handled();
}

FReply UCUBEFactScapeWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    UE_LOG(LogTemp, Warning, TEXT("FactScape: NativeOnMouseButtonDown Reached."));

    // 右クリック、または中クリックを押した時
    if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton || InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton || InMouseEvent.GetEffectingButton() == EKeys::MiddleMouseButton)
    {
        return FReply::Handled().CaptureMouse(TakeWidget());
    }
    return FReply::Unhandled();
}

FReply UCUBEFactScapeWidget::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    UE_LOG(LogTemp, Warning, TEXT("FactScape: NativeOnMouseButtonUp Reached."));

    if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton || InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton || InMouseEvent.GetEffectingButton() == EKeys::MiddleMouseButton)
    {
        // ロックを解除する
        return FReply::Handled().ReleaseMouseCapture();
    }
    return FReply::Unhandled();
}

FReply UCUBEFactScapeWidget::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    // 右クリックか中クリックを押しながらマウスを動かした場合、視点移動を行う
    if (InMouseEvent.IsMouseButtonDown(EKeys::LeftMouseButton) || InMouseEvent.IsMouseButtonDown(EKeys::RightMouseButton) || InMouseEvent.IsMouseButtonDown(EKeys::MiddleMouseButton))
    {
        UE_LOG(LogTemp, Warning, TEXT("FactScape: NativeOnMouseMove (Dragging) Reached."));

        PanOffset += InMouseEvent.GetCursorDelta();
        Invalidate(EInvalidateWidgetReason::Paint);
        return FReply::Handled();
    }
    return FReply::Unhandled();
}

UCUBEHexNavigatorSubsystem* UCUBEFactScapeWidget::GetPIESubsystem()
{
    if (GEngine)
    {
        for (const FWorldContext& Context : GEngine->GetWorldContexts())
        {
            if (Context.WorldType == EWorldType::PIE || Context.WorldType == EWorldType::Game)
            {
                if (UWorld* World = Context.World())
                {
                    return World->GetSubsystem<UCUBEHexNavigatorSubsystem>();
                }
            }
        }
    }
    return nullptr;
}