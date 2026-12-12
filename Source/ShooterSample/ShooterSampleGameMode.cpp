// Copyright Epic Games, Inc. All Rights Reserved.

#include "ShooterSampleGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "ShooterSampleAI.h"

void AShooterSampleGameMode::BeginPlay()
{
	Super::BeginPlay();
	UWorld* CurrentWorld = GetWorld();
	if (CurrentWorld)
	{
		APawn* MyPlayerPawn = UGameplayStatics::GetPlayerPawn(CurrentWorld, 0);
		if (IsValid(MyPlayerPawn))
		{
			TArray<AActor*> foundActors;
			UGameplayStatics::GetAllActorsOfClass(CurrentWorld, AShooterSampleAI::StaticClass(), foundActors);
			for (AActor* foundActor : foundActors)
			{
				AShooterSampleAI* AIController = Cast<AShooterSampleAI>(foundActor);
				if (AIController)
				{
					AIController->StartBehaviorTree(MyPlayerPawn);
				}
			}
		}
	}
}

AShooterSampleGameMode::AShooterSampleGameMode()
{
	// stub
}
