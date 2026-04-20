#include "CUBEAIController.h"
#include "CUBECharacter.h"
#include "CUBECharacterData.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Perception/AIPerceptionComponent.h"
#include "Engine/Engine.h"

ACUBEAIController::ACUBEAIController()
{
    // AIPerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerceptionComp"));
}

/* * ---------------------------------------------------------
 * 憑依（Possess）時の処理
 * ---------------------------------------------------------
 */
void ACUBEAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("Debug: OnPossess Called!"));

    // 憑依対象をCUBEキャラクターとしてキャスト
    ACUBECharacter* CUBEChar = Cast<ACUBECharacter>(InPawn);
    if (CUBEChar)
    {
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("Debug: CUBECharacter Cast Success!"));

        // キャラクター本体ではなく、セットされているDAからBehaviorTreeを取得
        if (CUBEChar->CharacterData && CUBEChar->CharacterData->AIBehavior)
        {
            FString BTName = CUBEChar->CharacterData->AIBehavior->GetName();
            if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("Debug: Running BT -> %s"), *BTName));

            RunBehaviorTree(CUBEChar->CharacterData->AIBehavior);
        }
        else
        {
            if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Debug: AIBehavior (in CharacterData) is NULL!"));
        }
    }
    else
    {
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Debug: Cast Failed! Not a CUBECharacter?"));
    }
}

/* * ---------------------------------------------------------
 * 古い記憶を破棄する処理
 * ---------------------------------------------------------
 */
void ACUBEAIController::CleanUpExpiredMemories()
{
    float CurrentTime = GetWorld()->GetTimeSeconds();

    for (auto It = ActiveMemories.CreateIterator(); It; ++It)
    {
        // タグに紐づく記憶の配列を取得する
        TArray<FCUBEMemoryRecord>& MemoryArray = It.Value().Records;

        // 配列の要素を削除する場合は，インデックスのずれを防ぐため逆順でループする
        for (int32 i = MemoryArray.Num() - 1; i >= 0; --i)
        {
            float ExpTime = MemoryArray[i].ExpirationTime;

            // 有効期限が設定されている（> 0.0）かつ，現在時刻がそれを過ぎている場合
            if (0.0f < ExpTime && ExpTime <= CurrentTime)
            {
                MemoryArray.RemoveAtSwap(i);
            }
        }

        // 古い記憶を消して，このタグに紐づく配列が空になった場合
        if (MemoryArray.IsEmpty())
        {
            // マップからタグ（キー）を取り除く
            It.RemoveCurrent();
        }
    }
}