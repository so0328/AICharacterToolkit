#include "BTTask/BTTask_CUBE_RunActionBehavior.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "CUBEActionDefinition.h"

UBTTask_CUBE_RunActionBehavior::UBTTask_CUBE_RunActionBehavior()
{
    NodeName = "CUBE: Run Action Behavior";

    // BBキーの型フィルタリングを UCUBEActionCard に限定
    ActionCardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_CUBE_RunActionBehavior, ActionCardKey), UCUBEActionDefinition::StaticClass());

    // 動的サブツリー注入用のタグ（親クラス UBTTask_RunBehaviorDynamic で要求されるタグ）
    InjectionTag = FGameplayTag::RequestGameplayTag(TEXT("CUBE.ActionSlot"), false);
}

EBTNodeResult::Type UBTTask_CUBE_RunActionBehavior::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
    if (BlackboardComp)
    {
        // 1. BBから UCUBEActionCard を取得
        if (UCUBEActionDefinition* ActionDef = Cast<UCUBEActionDefinition>(BlackboardComp->GetValueAsObject(ActionCardKey.SelectedKeyName)))
        {
            // 2. アクション定義の BehaviorTree を動的サブツリーとして注入
            if (ActionDef->ActionBehavior)
            {
                OwnerComp.SetDynamicSubtree(InjectionTag, ActionDef->ActionBehavior);
            }
        }
    }

    // 3. 親クラスの処理（注入されたツリーの実行）を呼び出す
    return Super::ExecuteTask(OwnerComp, NodeMemory);
}

FString UBTTask_CUBE_RunActionBehavior::GetStaticDescription() const
{
    return FString::Printf(TEXT("Run BT from ActionCard: %s"), *ActionCardKey.SelectedKeyName.ToString());
}