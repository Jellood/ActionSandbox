// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifyState_AttackTrace.h"
#include "ActionSandboxCharacter.h"

void UAnimNotifyState_AttackTrace::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (MeshComp)
	{
		PreviousSocketLocation = MeshComp->GetSocketLocation(SocketName);
	}
}

void UAnimNotifyState_AttackTrace::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	if (!MeshComp) return;

	AActionSandboxCharacter* Character = Cast<AActionSandboxCharacter>(MeshComp->GetOwner());
	if (Character)
	{
		const FVector CurrentSocketLocation = MeshComp->GetSocketLocation(SocketName);
		Character->PerformAttackTrace(PreviousSocketLocation, CurrentSocketLocation);
		PreviousSocketLocation = CurrentSocketLocation;
	}
}

void UAnimNotifyState_AttackTrace::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
}