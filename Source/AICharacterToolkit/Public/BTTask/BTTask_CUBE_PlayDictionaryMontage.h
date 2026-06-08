#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_CUBE_PlayDictionaryMontage.generated.h"

// タグの検索元を指定する列挙型
UENUM(BlueprintType)
enum class ECUBEMontageSearchSource : uint8
{
    EquipmanetTags UMETA(DisplayName = "Equipment Tags（装備依存）"),
    ActionIdentityTags UMETA(DisplayName = "Action Identity Tags（アクション依存）")
};

UCLASS()
class AICHARACTERTOOLKIT_API UBTTask_CUBE_PlayDictionaryMontage : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UBTTask_CUBE_PlayDictionaryMontage();

protected:
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
    virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

private:
    UPROPERTY(EditAnywhere, Category = "CUBE|Animation")
        ECUBEMontageSearchSource SearchSource;

    UPROPERTY()
        TObjectPtr<UBehaviorTreeComponent> CachedOwnerComp;

    UPROPERTY()
        TObjectPtr<UAnimMontage> PlayingMontage;

    UFUNCTION()
        void OnMontageEnded(UAnimMontage* Montage, bool bInterrupted);
};