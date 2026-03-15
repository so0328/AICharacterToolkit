#include "BTService/BTService_EvaluateActions.h"
#include "GameplayTagContainer.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "PROCharacter.h"
#include "PROVirtualEmulatorComponent.h"
#include "ActionCard.h"


UBTService_EvaluateActions::UBTService_EvaluateActions()
{
    NodeName = "Evaluate Action Cards";
    bNotifyTick = true; // 毎フレーム（設定したインターバル）TickNodeを呼ぶために必須

    // 選択できるキーの型を制限
    BestActionCardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_EvaluateActions, BestActionCardKey), UActionCard::StaticClass());
    TargetActorKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_EvaluateActions, TargetActorKey), AActor::StaticClass());
}

void UBTService_EvaluateActions::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

    UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
    AAIController* AIController = OwnerComp.GetAIOwner();
    if (!BlackboardComp || !AIController) return;

    APROCharacter* PROCharacter = Cast<APROCharacter>(AIController->GetPawn());
    if (!PROCharacter) return;

    // 1. スコア計算用のコンテキスト(FScoreContext)を構築
    FScoreContext Context;
    Context.OwnerActor = PROCharacter;
    Context.TargetActor = Cast<AActor>(BlackboardComp->GetValueAsObject(TargetActorKey.SelectedKeyName));

    // ターゲットがいる場合は距離を計算してコンテキストに入れる
    if (Context.TargetActor)
    {
        Context.DistanceToTarget = PROCharacter->GetDistanceTo(Context.TargetActor);
    }

    // 2. 最適なカードを探すループ処理
    UActionCard* BestCard = nullptr;
    float HighestScore = -1.0f;

    const TArray<TObjectPtr<UActionCard>>& Deck = PROCharacter->GetActionDeck();

    // スコア記録用の配列
    TArray<FThoughtLogData> TempLogs;

    for (UActionCard* Card : Deck)
    {
        if (!Card) continue;

        // ActionCard.cppで定義した共通計算ロジックを呼ぶ
        float CurrentScore = Card->CalculateScore(Context);

        // エミュレーターによる幻覚処理
        if (UPROVirtualEmulatorComponent* Emulator = PROCharacter->FindComponentByClass<UPROVirtualEmulatorComponent>())
        {
            // このアクションに対するオーバーライド設定が存在し，かつActiveになっているか
            if (FScoreOverrideData* OverrideData = Emulator->ScoreOverrides.Find(Card->ActionName))
            {
                if (OverrideData->bIsActive)
                {
                    // 現実のスコアを上書きしてAIに幻覚を見せる
                    CurrentScore = OverrideData->OverrideScore;
                }
            }
        }

        // アクション名と計算したスコアを記録する
        TempLogs.Add(FThoughtLogData(Card->ActionName, CurrentScore));

        if (CurrentScore > HighestScore)
        {
            HighestScore = CurrentScore;
            BestCard = Card;
        }
    }

    // スコア記録をスコアが高い順に並べ替える
    TempLogs.Sort([](const FThoughtLogData& A, const FThoughtLogData& B) {
        return A.Score > B.Score;
    });

    // キャラクターの受付窓口に提出し，電波を飛ばす
    PROCharacter->UpdateThoughtLogs(TempLogs);

    // 3. Blackboardの更新
    UActionCard* CurrentBest = Cast<UActionCard>(BlackboardComp->GetValueAsObject(BestActionCardKey.SelectedKeyName));

    // 現在実行中のカードと「違うカード」が選ばれた時だけ更新する
    if (BestCard != CurrentBest)
    {
        BlackboardComp->SetValueAsObject(BestActionCardKey.SelectedKeyName, BestCard);

        // BBに選択されたアクションを書き込む
        if (BestCard && BestCard->ActionBehavior)
        {
            FGameplayTag SlotTag = FGameplayTag::RequestGameplayTag(TEXT("CUBE.ActionSlot"));
            OwnerComp.SetDynamicSubtree(SlotTag, BestCard->ActionBehavior);
        }
    }
}