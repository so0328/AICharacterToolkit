#include "PROAIController.h"
#include "PROCharacter.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Perception/AIPerceptionComponent.h"
#include "Engine/Engine.h" // デバッグ表示用

// ---------------------------------------------------------
// 1. ここが消えていた可能性が高いコンストラクタ
// ---------------------------------------------------------
APROAIController::APROAIController()
{
    // Perceptionコンポーネントの生成
    AIPerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerceptionComp"));

    // 必要に応じてここでSenseConfigの設定などを行います
}

// ---------------------------------------------------------
// 2. デバッグ機能付きの Possess
// ---------------------------------------------------------
void APROAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    // ログ1：Possess自体が呼ばれたか？
    if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("Debug: OnPossess Called!"));

    if (APROCharacter* MyCharacter = Cast<APROCharacter>(InPawn))
    {
        // ログ2：キャスト成功
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("Debug: Character Cast Success!"));

        if (MyCharacter->AIBehavior)
        {
            // ログ3：BT実行
            FString BTName = MyCharacter->AIBehavior->GetName();
            if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("Debug: Running BT -> %s"), *BTName));

            RunBehaviorTree(MyCharacter->AIBehavior);
        }
        else
        {
            // ログ4：BTがない
            if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Debug: AIBehavior is NULL!"));
        }
    }
    else
    {
        // ログ5：クラス違い
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Debug: Cast Failed! Not a PROCharacter?"));
    }
}