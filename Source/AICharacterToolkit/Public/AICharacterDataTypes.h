// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "BehaviorTree/BehaviorTree.h"
#include "AICharacterDataTypes.generated.h"

/**
 * キャラクター作成に必要な要素をまとめた構造体
 */
USTRUCT(BlueprintType)
struct AICHARACTERTOOLKIT_API FAIDefinitionSettings
{
    GENERATED_BODY()

        // 作成するキャラクターの見た目（スケルタルメッシュ）
        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Appearance")
        TObjectPtr<USkeletalMesh> CharacterMesh;

    // キャラクターに持たせる武器（スタティックメッシュ）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Equipment")
        TObjectPtr<UStaticMesh> WeaponMesh;

    // 適用するAIロジック（ビヘイビアツリー）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
        TObjectPtr<UBehaviorTree> AIBehavior;

    // デフォルトコンストラクタ（初期化）
    FAIDefinitionSettings()
        : CharacterMesh(nullptr)
        , WeaponMesh(nullptr)
        , AIBehavior(nullptr)
    {}
};