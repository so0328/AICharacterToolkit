#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CUBEWillComponent.generated.h"

class UCUBEPurposeBase;
class ACUBEAIController;

UCLASS(ClassGroup=(CUBE), meta=(BlueprintSpawnableComponent))
class AICHARACTERTOOLKIT_API UCUBEWillComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UCUBEWillComponent();

    // –Ú“IƒŠƒXƒg
    UPROPERTY(Instanced, EditDefaultsOnly, BlueprintReadWrite, Category = "CUBE|Will")
        TArray<UCUBEPurposeBase*> PurposeCatalog;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "CUBE|Will~State")
        UCUBEPurposeBase* CurrentActivePurpose;

    UFUNCTION(BlueprintCallable, Category = "CUBE|Will")
        void EvaluateWill();
};