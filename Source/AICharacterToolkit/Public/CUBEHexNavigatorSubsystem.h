#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "CUBEHexUtility.h"
#include "CUBEHexNavigatorSubsystem.generated.h"

class ACUBECharacter;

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

    // キャラクターがマスを跨いだ時に呼ばれる処理
    UFUNCTION(BlueprintCallable, Category = "CUBE|Navigation")
        void RequestNavigationUpdate(ACUBECharacter* RequestingCharacter, FVector TargetLocation);

    UFUNCTION(BlueprintCallable, Category = "CUBE|HexMatrix")
        void AddFactToHex(FCUBEHexIndex TargetHex, FName FactTag, float Intensity);
};