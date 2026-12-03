#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "CUBEHexTypes.h"
#include "CUBEHexUtility.generated.h"

/*
*   Hex空間の数学的計算を行うライブラリ
*/
UCLASS()
class AICHARACTERTOOLKIT_API UCUBEHexUtility : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    // ワールド座標からHexインデックス(Q, R)を計算
    UFUNCTION(BlueprintPure, Category = "CUBE|HexMath")
        static FCUBEHexIndex WorldToHex(const FVector& WorldLocation, float HexSize);

    // Hexインデックス(Q, R) からマスの中心ワールド座標を計算
    UFUNCTION(BlueprintPure, Category = "CUBE|HexMath")
        static FVector HexToWorld(const FCUBEHexIndex& HexIndex, float HexSize, float ZHeight = 0.0f);

    // 小数点付きのQ, Rを最も近い整数のHexインデックスに丸める
    UFUNCTION(BlueprintPure, Category = "CUBE|HexMath")
        static FCUBEHexIndex HexRound(float FractionalQ, float FractionalR);

    // 指定したインデックスの「隣接する6マス」のインデックスを取得
    UFUNCTION(BlueprintPure, Category = "CUBE|HexMath")
        static TArray<FCUBEHexIndex> GetNeighbors(const FCUBEHexIndex& CenterIndex);

    // Factタグ名から固有の色を決定
    UFUNCTION(BlueprintPure, Category = "CUBE|HexMath")
        static FLinearColor GenerateColorFromFactTag(FName FactTag);
};