#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CUBEBodyTypeDataAsset.generated.h"

class UAnimInstance;

/*
 * C.U.B.E. キャラクターの体格とアニメーション定義を保持するアセット
 * メッシュのスケルトン構造に応じた位置補正や、武器などの装備品をアタッチするための
 * ソケット（ボーン）マッピング情報を提供する。
 */
UCLASS(BlueprintType)
class AICHARACTERTOOLKIT_API UCUBEBodyTypeDataAsset : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    // アセット名
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CUBE|BodyType|Identity")
        FName DisplayName;

    // --- アニメーション ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|BodyType|Animation")
        TSubclassOf<UAnimInstance> AnimBlueprintClass;

    // --- メッシュトランスフォーム補正 ---
    // (デフォルト値は Manny / Quinn などの標準的なZ軸ズレ補正を想定)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|BodyType|Transform")
        FVector MeshLocation = FVector(0.0f, 0.0f, -90.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|BodyType|Transform")
        FRotator MeshRotation = FRotator(0.0f, -90.0f, 0.0f);

    // --- アタッチメント（装備ソケット）定義 ---
    // 論理的な装備部位（例: "MainHand"）と実際のスケルトンのボーン名（例: "hand_r"）を紐づける
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|BodyType|Attachments")
        TMap<FString, FName> AttachmentMap;

    /*
    *   ---アニメーション辞書---
    *   Key: 装備カテゴリタグ，アクションタグ
    *   Value: この骨格専用のアニメーションモンタージュ
    */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|BodyType|Animation")
        TMap <FGameplayTag, TObjectPtr<UAnimMontage>> AnimationDictionary;
};