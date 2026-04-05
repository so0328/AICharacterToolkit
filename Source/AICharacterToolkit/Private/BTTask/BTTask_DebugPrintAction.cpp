#include "BTTask/BTTask_DebugPrintAction.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "CUBEActionDefinition.h"
#include "Engine/Engine.h"

UBTTask_DebugPrintAction::UBTTask_DebugPrintAction()
{
    NodeName = "Debug Print Action Card";

    // エディタのドロップダウンで選択できるBlackboardのキーを、Object型（UCUBEActionCard）のみに制限する
    BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_DebugPrintAction, BlackboardKey), UCUBEActionDefinition::StaticClass());
}

EBTNodeResult::Type UBTTask_DebugPrintAction::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
    if (!BlackboardComp)
    {
        return EBTNodeResult::Failed;
    }

    // Blackboardからキーに設定されたオブジェクトを取得し、UCUBEActionCardにキャスト
    UCUBEActionDefinition* ActionDef = Cast<UCUBEActionDefinition>(BlackboardComp->GetValueAsObject(BlackboardKey.SelectedKeyName));

    FString ActionNameStr = TEXT("None");
    if (ActionDef)
    {
        // 取得成功したらActionNameを文字列に変換
        ActionNameStr = ActionDef->ActionName.ToString();
    }

    // 表示するメッセージを作成
    FString Message = FString::Printf(TEXT("=== AI実行中: %s ==="), *ActionNameStr);

    // 画面左上にシアン色で2秒間表示
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Cyan, Message);
    }

    // Succeededを返す
    return EBTNodeResult::Succeeded;
}

FString UBTTask_DebugPrintAction::GetStaticDescription() const
{
    return FString::Printf(TEXT("Print ActionName from: %s"), *BlackboardKey.SelectedKeyName.ToString());
}