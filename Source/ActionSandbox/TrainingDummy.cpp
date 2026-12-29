// Copyright Epic Games, Inc. All Rights Reserved.

#include "TrainingDummy.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ATrainingDummy::ATrainingDummy()
{
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	RootComponent = MeshComp;
	CurrentHealth = MaxHealth;
}

// Called when the game starts or when spawned
void ATrainingDummy::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
}

float ATrainingDummy::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (bIsDead || DamageAmount <= 0.0f)
	{
		return 0.0f;
	}

	const float PreviousHealth = CurrentHealth;
	CurrentHealth = FMath::Max(0.0f, CurrentHealth - DamageAmount);
	if (GEngine)
	{
		const FString DebugMsg = FString::Printf(TEXT("%s HP: %.1f / %.1f"), *GetName(), CurrentHealth, MaxHealth);
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Orange, DebugMsg);
	}

	if (CurrentHealth <= 0.0f)
	{
		HandleDeath();
	}

	return PreviousHealth - CurrentHealth;
}

void ATrainingDummy::HandleDeath()
{
	bIsDead = true;
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (GEngine)
	{
		const FString DeathMsg = FString::Printf(TEXT("%s is dead!"), *GetName());
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, DeathMsg);
	}
}
