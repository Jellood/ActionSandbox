// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "AnimNotifyState_AttackTrace.generated.h"

/**
 *  AnimNotifyState that performs continuous socket-based melee traces between animation frames
 */
UCLASS(meta = (DisplayName = "Attack Trace"))
class ACTIONSANDBOX_API UAnimNotifyState_AttackTrace : public UAnimNotifyState
{
	GENERATED_BODY()

public:

	/** Socket on the skeletal mesh used to track the attack trajectory */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	FName SocketName = FName("hand_r");

	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;

private:

	/** Per-mesh socket positions from the previous frame to prevent cross-actor state corruption */
	TMap<TWeakObjectPtr<USkeletalMeshComponent>, FVector> PreviousSocketLocations;
};
