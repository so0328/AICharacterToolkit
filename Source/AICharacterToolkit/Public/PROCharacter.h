#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PROActionManagerComponent.h"
#include "PROCharacter.generated.h"

class UBehaviorTree;
class UActionCard;

// 思考データの型（構造体）
USTRUCT(BlueprintType)
struct FThoughtLogData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thought")
        FName ActionName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thought")
        float Score;

    // 初期化用のコンストラクタ
    FThoughtLogData() : ActionName(NAME_None), Score(0.0f) {}
    FThoughtLogData(FName InName, float InScore) :ActionName(InName), Score(InScore) {}
};

// デリゲートの宣言
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnThoughtUpdatedDelegate);

// キャラクタークラス
UCLASS()
class AICHARACTERTOOLKIT_API APROCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    APROCharacter();

    // コンポーネント追加
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
        UPROActionManagerComponent* ActionManager;

    // ログ出力やUIで使うための表示名
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
        FString CharacterDisplayName = TEXT("");

    // 初期装備
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Equipment")
        UPROWeaponDataAsset* DefaultWeapon;

    // アクションカードデッキ（選択されたカードリスト）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Deck")
        TArray<TObjectPtr<UActionCard>> ActionDeck;

    // BTをセット
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
        UBehaviorTree* AIBehavior;

    // アクションカードデッキを取得する
    const TArray<TObjectPtr<UActionCard>>& GetActionDeck() const { return ActionDeck; }

    // 思考が更新されたことを知らせる電波
    UPROPERTY(BlueprintAssignable, Category = "AI|Thought")
        FOnThoughtUpdatedDelegate OnThoughtUpdated;

    // 結果置き場：最新の思考スコア一覧
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI|Thought")
        TArray<FThoughtLogData> CurrentThoughtLogs;

    // 受付窓口：思考結果を更新して電波を飛ばす関数
    UFUNCTION(BlueprintCallable, Category = "AI|Thought")
        void UpdateThoughtLogs(const TArray<FThoughtLogData>& NewLogs);


    // 将来的な拡張（視界の開始位置など）のために用意
    virtual void PossessedBy(AController* NewController) override;

    virtual void BeginPlay() override;
};