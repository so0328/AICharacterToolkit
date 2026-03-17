#include "CUBEAIController.h"
#include "CUBECharacter.h"
#include "CUBECharacterData.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Perception/AIPerceptionComponent.h"
#include "Engine/Engine.h"

ACUBEAIController::ACUBEAIController()
{
    AIPerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerceptionComp"));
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