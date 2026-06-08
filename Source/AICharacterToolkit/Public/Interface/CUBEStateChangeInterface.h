#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Engine/HitResult.h"
#include "CUBEStateChangeInterface.generated.h"

class UCUBEActionDefinition;
class AActor;

UINTERFACE(MinimalAPI)
class UCUBEStateChangeInterface : public UInterface
{
    GENERATED_BODY()
};

class AICHARACTERTOOLKIT_API ICUBEStateChangeInterface
{
    GENERATED_BODY()

public:
    virtual void ReceiveActionHit(const FHitResult& HitResult, AActor* Instigator, const UCUBEActionDefinition* ActionDef) = 0;
};