#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CUBEHexTypes.h"
#include "CUBECharacter.generated.h"

class UBehaviorTree;
class UCUBEActionManagerComponent;
class UCUBECharacterData;

/*
 * AIの思考結果を保持するデータ構造
 */
USTRUCT(BlueprintType)
struct FCUBEThoughtLogData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|AI|Thought")
        FName ActionName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|AI|Thought")
        float Score;

    FCUBEThoughtLogData() : ActionName(NAME_None), Score(0.0f) {}
    FCUBEThoughtLogData(FName InName, float InScore) : ActionName(InName), Score(InScore) {}
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCUBEThoughtUpdatedDelegate);

/*
 * 全キャラクター共通の器（ベースクラス）
 * UCUBECharacterData をセットすることで個別のキャラクターとしての見た目や振る舞いが動的に構築される
 */
UCLASS()
class AICHARACTERTOOLKIT_API ACUBECharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ACUBECharacter();

protected:
    // Actor Lifecycle
    virtual void BeginPlay() override;
    virtual void PossessedBy(AController* NewController) override;

public:
    // エディタ連動機能
    // レベル配置時やプロパティ変更時にDAの内容を即座に反映させるためのフック
    virtual void OnConstruction(const FTransform& Transform) override;
    virtual void Destroyed() override;

#if WITH_EDITOR
    virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

public:
    // --- コンポーネント & データ ---

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CUBE|Components")
        TObjectPtr<UCUBEActionManagerComponent> ActionManager;

    // キャラクターの個性を決定づけるコアデータ（これを取り替えることで別キャラになる）
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CUBE|Data")
        TObjectPtr<UCUBECharacterData> CharacterData;

    // --- 思考（Thought）システム ---

    UPROPERTY(BlueprintAssignable, Category = "CUBE|AI|Thought")
        FOnCUBEThoughtUpdatedDelegate OnThoughtUpdated;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CUBE|AI|Thought")
        TArray<FCUBEThoughtLogData> CurrentThoughtLogs;

    // 最新の思考スコアをUIやサブシステムへ伝達する
    UFUNCTION(BlueprintCallable, Category = "CUBE|AI|Thought")
        void UpdateThoughtLogs(const TArray<FCUBEThoughtLogData>& NewLogs);

    // 現在自分がいるHexマスの番地
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CUBE|Hex")
        FCUBEHexIndex CurrentHexIndex;

    // 空間システムからPushされる周囲6マスの情報
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CUBE|Hex")
        TArray<FCUBEHexCellData> HexOptions;

private:
    // --- 内部処理 ---

    // CharacterData (DA) の設定パラメータを読み込み、メッシュや装備などの実体に適用する
    void ApplyCharacterData();
};