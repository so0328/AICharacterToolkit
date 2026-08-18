#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "CUBEActionDefinition.h"
#include "CUBEActionManagerComponent.generated.h"

class UCUBEEquipmentDataAsset;

/*
 * キャラクターのアクション・装備状態を管理するコンポーネント
 * 装備品のスポーン・アタッチ、タグ（AI認識用）の付与・解除を担う
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnActionDeckUpdated);

UCLASS(ClassGroup = (CUBE), meta = (BlueprintSpawnableComponent))
class AICHARACTERTOOLKIT_API UCUBEActionManagerComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UCUBEActionManagerComponent();

    UPROPERTY(BlueprintAssignable, Category = "CUBE|Events")
        FOnActionDeckUpdated OnActionDeckUpdated;

    // --- Equipment Management ---

    // データアセットに基づき装備品をスポーンし、体格データに合わせたソケットへアタッチする
    // 完了後自動的に UpdateActiveDeck()を呼び出して手札を最新化する
    UFUNCTION(BlueprintCallable, Category = "CUBE|Equipment")
        void EquipWeapon(const UCUBEEquipmentDataAsset* NewEquipmentData);

    // --- Action Deck Management ---

    // キャラクターの基本手札と，現在の装備品からの拡張手札を合成し，ActiveActionDeckを更新する
    UFUNCTION(BlueprintCallable, Category = "CUBE|Action")
        void UpdateActiveDeck();

    // 有効期限の切れたFEアクション（環境から与えられるアクション）を削除する
    UFUNCTION(BlueprintCallable, Category = "CUBE|Action")
        void CleanUpExpiredActions();

    // 環境などから外部アクションを受け取り，手札に追加する（または有効期限の延長）
    UFUNCTION(BlueprintCallable, Category = "CUBE|Action")
        void AddOrUpdateAction(const UCUBEActionDefinition* ActionDef, ECUBEActionSource SourceType, float Lifespan, AActor* TargetActor = nullptr, FVector TargetLocation = FVector::ZeroVector);

    // 実行が完了した一時的なアクションを手札から破棄し，状態をクリアする
    UFUNCTION(BlueprintCallable, Category = "CUBE|Action")
        void ConsumeAction(const UCUBEActionDefinition* ActionDefToConsume);

    // --- State: Action ---

    // 思考・実行用：現在使用可能なすべてのアクション（基本アクション＋装備品アクション＋FEアクション）
    UPROPERTY(BlueprintReadOnly, Category = "CUBE|State|Action")
        TArray <FCUBEActionContext> ActiveActionDeck;

    // 実行用：CoreBT(BTService_CUBE_EvaluateAction)によって選ばれた，現在実行すべきアクション
    UPROPERTY(BlueprintReadWrite, Category = "CUBE|State|Action")
        FCUBEActionContext CurrentActiveAction;

    UPROPERTY(BlueprintReadOnly , Category = "CUBE|Action")
        TArray<AActor*> CurrentActionHitTargets;

    UFUNCTION(BlueprintCallable, Category = "CUBE|Action")
        void ClearHitTargets() { CurrentActionHitTargets.Empty(); }

    UFUNCTION(BlueprintCallable, Category = "CUBE|Action")
        void OnWeaponOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    // --- State: Equipment & Tags ---

    // 現在装備している実体アクター
    UPROPERTY(BlueprintReadOnly, Category = "CUBE|State|Equipment")
        TObjectPtr<AActor> CurrentEquipmentActor;

    // UpdateActiveDeck() で拡張手札を読み込むために保持しておくDAのキャッシュ
    UPROPERTY(BlueprintReadOnly, Category = "CUBE|State|Equipment")
        TObjectPtr<const UCUBEEquipmentDataAsset> CurrentEquipmentData;

    // 現在AIが認識している自身の状態・特性タグ（武器由来のタグ等を含む）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|State|Tags")
        FGameplayTagContainer ActiveTags;

    // --- Animation ---

    // 渡されたタグコンテナから体格データのアニメーション辞書に合致するモンタージュを検索して返す
    UFUNCTION(BlueprintCallable, Category = "CUBE|Action")
        UAnimMontage* GetMontageFromDictionary(const FGameplayTagContainer& SearchTags) const;
};