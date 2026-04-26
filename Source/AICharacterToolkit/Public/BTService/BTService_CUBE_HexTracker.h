#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "BTService_CUBE_HexTracker.generated.h"

class ACUBECharacter;

/*
*   NodeMemoryを使用してCast負荷をゼロにした軽量Tracker
*/
struct FHexTrackerMemory
{
    // 実行キャラクターのキャッシュ
    TWeakObjectPtr<ACUBECharacter> CachedCharacter;

    // ターゲットのキャッシュ
    UObject* LastRawTargetObject = nullptr;
    TWeakObjectPtr<AActor> CachedTargetActor;
};

/*
*   キャラクターの移動に伴う「マスの境界跨ぎ」を監視し，
*   空間システムへの情報提供を要求する発信機
*/
UCLASS()
class AICHARACTERTOOLKIT_API UBTService_CUBE_HexTracker : public UBTService_BlackboardBase
{
    GENERATED_BODY()

public:
    UBTService_CUBE_HexTracker();

    // NodeMemoryのサイズをシステムに教える
    virtual uint16 GetInstanceMemorySize() const override;

protected:
    // このノードがアクティブになった最初の1回だけ呼ばれる
    virtual void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

    virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

public:
    // 対象アクターを取得するBBキー
    UPROPERTY(EditAnywhere, Category = "CUBE|Blackboard")
        FBlackboardKeySelector TargetActorKey;

    // 目的地の座標を取得するBBキー
    UPROPERTY(EditAnywhere, Category = "CUBE|Blackboard")
        FBlackboardKeySelector TargetLocationKey;
};