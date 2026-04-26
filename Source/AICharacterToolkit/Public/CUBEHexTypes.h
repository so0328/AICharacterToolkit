#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "CUBEHexTypes.generated.h"

/*
*   Hex空間のインデックスを表す構造体
*   q, r の2軸で管理する
*/
USTRUCT(BlueprintType)
struct FCUBEHexIndex
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Hex")
        int32 Q;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Hex")
        int32 R;

    FCUBEHexIndex() : Q(0), R(0) {}
    FCUBEHexIndex(int32 InQ, int32 InR) : Q(InQ), R(InR) {}

    // 比較演算子（TMapのキーとして使用するため）
    bool operator==(const FCUBEHexIndex& Other) const
    {
        return Q == Other.Q && R == Other.R;
    }
};

// TMapのキーとして使うためのハッシュ関数
FORCEINLINE uint32 GetTypeHash(const FCUBEHexIndex& Index)
{
    return HashCombine(GetTypeHash(Index.Q), GetTypeHash(Index.R));
}

/*
*   空間からキャラクターへPushされる「1マス分の情報」
*   これを6方向分にして渡す
*/
USTRUCT(BlueprintType)
struct FCUBEHexCellData
{
    GENERATED_BODY()

    // このマスの中心座標
    UPROPERTY(BlueprintReadOnly, Category = "CUBE|Hex")
        FVector CenterLocation = FVector::ZeroVector;

    // HexNavigatorが算出した「目的地への推奨度」
    UPROPERTY(BlueprintReadOnly, Category = "CUBE|Hex")
        float NavScore = 0.0f;

    // FactMatrixがPushする「空間情報（事実タグ）とその強度」
    UPROPERTY(BlueprintReadOnly, Category = "CUBE|Hex")
        TMap<FName, float> PresentFacts;
};