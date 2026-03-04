#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PROActionManagerComponent.h"
#include "PROCharacter.generated.h"

class UBehaviorTree;
class UActionCard;

UCLASS()
class AICHARACTERTOOLKIT_API APROCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    APROCharacter();

    // コンポーネント追加
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
        UPROActionManagerComponent* ActionManager;

    // 初期装備
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Equipment")
        UPROWeaponDataAsset* DefaultWeapon;

    // アクションカードデッキ（選択されたカードリスト）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Deck")
        TArray<TObjectPtr<UActionCard>> ActionDeck;

    // BTをセット
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
        UBehaviorTree* AIBehavior;

    // 将来的な拡張（視界の開始位置など）のために用意
    virtual void PossessedBy(AController* NewController) override;

    virtual void BeginPlay() override;
};