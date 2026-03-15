#include "BTTask/BTTask_RunActionBehavior.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "ActionCard.h"

UBTTask_RunActionBehavior::UBTTask_RunActionBehavior()
{
    NodeName = "Run Action Behavior";

    // 選択できるBlackboardのキーを、Object型（UBehaviorTree）のみに制限する
    BehaviorAssetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_RunActionBehavior, BehaviorAssetKey), UActionCard::StaticClass());

    // 内部的に使用するシステム用タグをデフォルト設定（ユーザーには意識させない）
    InjectionTag = FGameplayTag::RequestGameplayTag(TEXT("CUBE.ActionSlot"), false);
}

EBTNodeResult::Type UBTTask_RunActionBehavior::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
    if (BlackboardComp)
    {
        // 1. Blackboardから実行したいBTアセットを取得
        UBehaviorTree* SubTree = Cast<UBehaviorTree>(BlackboardComp->GetValueAsObject(BehaviorAssetKey.SelectedKeyName));

        if (SubTree)
        {
            // 2. 取得したBTアセットを、親クラス（RunBehaviorDynamic）の機能を使って自分自身に注入する
            OwnerComp.SetDynamicSubtree(InjectionTag, SubTree);
        }
    }

    // 3. 親クラスの実行処理（注入されたツリーの実行）
    return Super::ExecuteTask(OwnerComp, NodeMemory);
}

FString UBTTask_RunActionBehavior::GetStaticDescription() const
{
    // エディタ上でノードに表示される分かりやすい説明
    return FString::Printf(TEXT("Run BT from BB: %s"), *BehaviorAssetKey.SelectedKeyName.ToString());
}