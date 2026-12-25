// Copyright Epic Games, Inc. All Rights Reserved.

#include "AnimNotifyState_AttackTrace.h"
#include "ActionSandboxCharacter.h"

void UAnimNotifyState_AttackTrace::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (MeshComp && MeshComp->DoesSocketExist(SocketName))
	{
		PreviousSocketLocations.Add(MeshComp, MeshComp->GetSocketLocation(SocketName));
	}
}

void UAnimNotifyState_AttackTrace::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	if (!MeshComp || !MeshComp->DoesSocketExist(SocketName))
	{
		return;
	}

	if (AActionSandboxCharacter* Character = Cast<AActionSandboxCharacter>(MeshComp->GetOwner()))
	{
		const FVector CurrentSocketLocation = MeshComp->GetSocketLocation(SocketName);

		if (FVector* PrevLocation = PreviousSocketLocations.Find(MeshComp))
		{
			Character->PerformAttackTrace(*PrevLocation, CurrentSocketLocation);
			*PrevLocation = CurrentSocketLocation;
		}
		else
		{
			PreviousSocketLocations.Add(MeshComp, CurrentSocketLocation);
		}
	}
}

void UAnimNotifyState_AttackTrace::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (MeshComp)
	{
		PreviousSocketLocations.Remove(MeshComp);
	}
}
