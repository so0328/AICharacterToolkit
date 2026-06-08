#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "AnimNotifyState_CUBE_WeaponTrace.generated.h"

UCLASS()
class AICHARACTERTOOLKIT_API UAnimNotifyState_CUBE_WeaponTrace : public UAnimNotifyState
{
    GENERATED_BODY()

public:
    UAnimNotifyState_CUBE_WeaponTrace();

    virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
    virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
};