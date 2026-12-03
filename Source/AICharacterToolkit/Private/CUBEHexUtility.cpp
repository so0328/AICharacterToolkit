#include "CUBEHexUtility.h"

FCUBEHexIndex UCUBEHexUtility::WorldToHex(const FVector& WorldLocation, float HexSize)
{
    if (HexSize <= 0.0f) return FCUBEHexIndex(0, 0);

    // UE座標系（X=前方，Y＝右方）に対して，X軸方向に尖るHexの計算式
    float FractionalQ = (WorldLocation.X * (2.0f / 3.0f)) / HexSize;
    float FractionalR = (( - 1.0f / 3.0f) * WorldLocation.X + (UE_SQRT_3 / 3.0f) * WorldLocation.Y) / HexSize;

    return HexRound(FractionalQ, FractionalR);
}

FVector UCUBEHexUtility::HexToWorld(const FCUBEHexIndex& HexIndex, float HexSize, float ZHeight)
{
    float X = HexSize * (3.0f / 2.0f) * HexIndex.Q;
    float Y = HexSize * UE_SQRT_3 * (HexIndex.R + (HexIndex.Q / 2.0f));

    return FVector(X, Y, ZHeight);
}

FCUBEHexIndex UCUBEHexUtility::HexRound(float FractionalQ, float FractionalR)
{
    // 丸め誤差を防ぐために，一度 (q, r, s) に変換して計算
    float FractionalS = -FractionalQ - FractionalR;

    int32 RQ = FMath::RoundToInt(FractionalQ);
    int32 RR = FMath::RoundToInt(FractionalR);
    int32 RS = FMath::RoundToInt(FractionalS);

    float QDiff = FMath::Abs(RQ - FractionalQ);
    float RDiff = FMath::Abs(RR - FractionalR);
    float SDiff = FMath::Abs(RS - FractionalS);

    // 差が最も大きい軸の値を再計算して整合性を保つ
    if (QDiff > RDiff && QDiff > SDiff)
    {
        RQ = -RR - RS;
    }
    else if (RDiff > SDiff)
    {
        RR = -RQ - RS;
    }

    return FCUBEHexIndex(RQ, RR);
}

TArray<FCUBEHexIndex> UCUBEHexUtility::GetNeighbors(const FCUBEHexIndex& CenterIndex)
{
    TArray<FCUBEHexIndex> Neighbors;
    Neighbors.Reserve(6);

    // Q, R 軸における隣接6方向のオフセット定義
    const FCUBEHexIndex Directions[6] = {
        FCUBEHexIndex(1, 0), FCUBEHexIndex(1, -1), FCUBEHexIndex(0, -1),
        FCUBEHexIndex(-1, 0), FCUBEHexIndex(-1, 1), FCUBEHexIndex(0, 1)
    };

    for (int i = 0; i < 6; ++i)
    {
        Neighbors.Add(FCUBEHexIndex(CenterIndex.Q + Directions[i].Q, CenterIndex.R + Directions[i].R));
    }

    return Neighbors;
}

FLinearColor UCUBEHexUtility::GenerateColorFromFactTag(FName FactTag)
{
    // Factタグ名からハッシュ値を取得
    uint32 Hash = GetTypeHash(FactTag.ToString());

    float Hue = FMath::Fmod((float)(Hash), 360.0f);

    float Saturation = 0.8f;    // 彩度
    float Value = 0.9f;         // 明度

    return FLinearColor(Hue, Saturation, Value, 1.0f).HSVToLinearRGB();
}