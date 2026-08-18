#include "CUBEAIController.h"
#include "CUBECharacter.h"
#include "CUBECharacterData.h"
#include "CUBEWillComponent.h"
#include "CUBEPurposeBase.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Engine/Engine.h"

ACUBEAIController::ACUBEAIController()
{
    WillComponent = CreateDefaultSubobject<UCUBEWillComponent>(TEXT("WillComponent"));
}

/* * ---------------------------------------------------------
 * 憑依（Possess）時の処理
 * ---------------------------------------------------------
 */
void ACUBEAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("Debug: OnPossess Called."));

    // 憑依対象をCUBEキャラクターとしてキャスト
    ACUBECharacter* CUBEChar = Cast<ACUBECharacter>(InPawn);
    if (CUBEChar)
    {
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("Debug: CUBECharacter Cast Success."));

        // キャラクターDAからBehaviorTreeを取得
        if (CUBEChar->CharacterData && CUBEChar->CharacterData->AIBehavior)
        {
            FString BTName = CUBEChar->CharacterData->AIBehavior->GetName();
            if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("Debug: Running BT -> %s"), *BTName));

            RunBehaviorTree(CUBEChar->CharacterData->AIBehavior);
        }
        else
        {
            if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Debug: AIBehavior (in CharacterData) is NULL."));
        }

        // --- 目的の初期化 ---
        if (CUBEChar->CharacterData && WillComponent)
        {
            WillComponent->PurposeCatalog.Empty();

            for (UCUBEPurposeBase* TemplatePurpose : CUBEChar->CharacterData->InitialPurposes)
            {
                if (TemplatePurpose)
                {
                    UCUBEPurposeBase* NewPurpose = DuplicateObject<UCUBEPurposeBase>(TemplatePurpose, this);
                    WillComponent->PurposeCatalog.Add(NewPurpose);
                }
            }

            WillComponent->EvaluateWill();
        }
    }
    else
    {
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Debug: Cast Failed. Not a CUBECharacter?"));
    }
}

/* * ---------------------------------------------------------
 * 古い記憶を破棄する処理
 * ---------------------------------------------------------
 */
void ACUBEAIController::CleanUpExpiredMemories()
{
    float CurrentTime = GetWorld()->GetTimeSeconds();
    bool bMemoryChanged = false;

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
                bMemoryChanged = true;
            }
        }

        // 古い記憶を消して，このタグに紐づく配列が空になった場合
        if (MemoryArray.IsEmpty())
        {
            // マップからタグ（キー）を取り除く
            It.RemoveCurrent();
            bMemoryChanged = true;
        }
    }
}

/* * ---------------------------------------------------------
 * 記憶の追加とBBへの書き込み
 * ---------------------------------------------------------
 */
void ACUBEAIController::AddOrUpdateMemory(FGameplayTag MeaningTag, const FCUBEMemoryRecord& NewRecord)
{
    // 記憶の更新
    FCUBEMemoryRecordContainer& Container = ActiveMemories.FindOrAdd(MeaningTag);
    int32 Index = Container.Records.IndexOfByKey(NewRecord);
    if (Index != INDEX_NONE)
    {
        Container.Records[Index] = NewRecord;
    }
    else
    {
        Container.Records.Add(NewRecord);
    }

    // ブラックボードへの書き込み
    // エディタで設定した辞書の中に今回受け取った意味タグが存在するか
    if (MemoryToBlackboardMap.Contains(MeaningTag))
    {
        // 辞書からBBキー名を取り出す
        FName BBKeyName = MemoryToBlackboardMap[MeaningTag];

        if (UBlackboardComponent* BBComp = GetBlackboardComponent())
        {
            BBComp->SetValueAsObject(BBKeyName, NewRecord.TargetActor);

            if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Orange, FString::Printf(TEXT("BB Update: [%s] キーに %s をセットしました"), *BBKeyName.ToString(), *NewRecord.TargetActor->GetName()));
        }
    }
}

/* * ---------------------------------------------------------
 * 意思決定(Core)からのスコア通知受信
 * ---------------------------------------------------------
 */
void ACUBEAIController::NotifyCoreScore(float HighestScore)
{
    ACUBECharacter* CUBEChar = Cast<ACUBECharacter>(GetPawn());
    if (!CUBEChar || !CUBEChar->CharacterData) return;

    float Threshold = CUBEChar->CharacterData->IdleScoreThreshold;

    // 最高スコアが閾値を下回った場合
    if (HighestScore < Threshold)
    {
        if (!bIsIdleState)
        {
            bIsIdleState = true;
            if (WillComponent)
            {
                if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Yellow, TEXT("Message From Core: 暇になりました． Willを起動します．"));
                WillComponent->EvaluateWill();
            }
        }
    }
    else
    {
        // 閾値以上のスコアが出ている場合（目の前にやることがある）
        bIsIdleState = false;
    }
}