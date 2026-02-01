#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "AIBodyTypeDataAsset.generated.h"

class UAnimInstance;

/**
 * 体格定義データ
 * アニメーション、メッシュ位置補正、装備ソケットの定義を保持
 */
UCLASS(BlueprintType)
class AICHARACTERTOOLKIT_API UAIBodyTypeDataAsset : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    // --- アニメーション設定 ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Body")
        TSubclassOf<UAnimInstance> AnimBlueprintClass;

    // --- 位置合わせ設定 (Mannyなら Z=-90 が基本) ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Body")
        FVector MeshLocation = FVector(0.0f, 0.0f, -90.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Body")
        FRotator MeshRotation = FRotator(0.0f, -90.0f, 0.0f);

    // --- 装備マッピング (武器実装への布石) ---
    // 例: Key="MainHand" -> Value="hand_r"
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attachments")
        TMap<FString, FName> AttachmentMap;
};