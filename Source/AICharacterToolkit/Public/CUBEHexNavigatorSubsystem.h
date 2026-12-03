#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "CUBEHexUtility.h"
#include "CUBEHexNavigatorSubsystem.generated.h"

class ACUBECharacter;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFactMatrixUpdated);

/*
*   C.U.B.E.専用の軽量ナビゲーションシステム
*/
UCLASS()
class AICHARACTERTOOLKIT_API UCUBEHexNavigatorSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    // Hexの1マスのサイズ
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Navigation")
        float GlobalHexSize = 50.0f;

    TMap<FCUBEHexIndex, TMap<FName, float>> FactMatrix;

    // 情報更新時に発火
    UPROPERTY(BlueprintAssignable, Category = "CUBE|HexMatrix")
        FOnFactMatrixUpdated OnFactMatrixUpdated;

    // キャラクターがマスを跨いだ時に呼ばれる処理
    UFUNCTION(BlueprintCallable, Category = "CUBE|Navigation")
        void RequestNavigationUpdate(ACUBECharacter* RequestingCharacter, FVector TargetLocation);

    UFUNCTION(BlueprintCallable, Category = "CUBE|HexMatrix")
        void AddFactToHex(FCUBEHexIndex TargetHex, FName FactTag, float Intensity);

    // 指定したFactタグを持たない最も近いマスの座標を検索し，OutTargetLocationに入れる
    UFUNCTION(BlueprintCallable, Category = "CUBE|HexMatrix")
        bool FindNearestHexWithoutFact(FVector StartLocation, FName AvoidFactTag, int32 MaxSearchStep, FVector& OutTargetLocation);

    // Hex空間の情報を読み取る
    UFUNCTION(BlueprintCallable, Category = "CUBE|HexMatrix")
        TArray<FCUBEHexCellData> GetAllActiveFactCells() const;

    // 移動可能なHex領域を取得する
    UFUNCTION(BlueprintCallable, Category = "CUBE|HexMatrix")
        TArray<FCUBEHexIndex> ScanNavigableHexGrid(FVector CenterLocation, int32 RadiusInHex) const;
};