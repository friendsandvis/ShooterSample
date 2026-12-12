// Fill out your copyright notice in the Description page of Project Settings.


#include "ShooterSampleAI.h"
#include "Kismet/GameplayStatics.h"
#include"Runtime/AIModule/Classes/BehaviorTree/BlackboardComponent.h"
#include "ShooterSampleCharacter.h"

void AShooterSampleAI::BeginPlay()
{
	Super::BeginPlay();
	PlayerCharacter = nullptr;
	OwnCharacter = nullptr;
	UWorld* CurrentWorld = GetWorld();
	if (CurrentWorld)
	{
		APawn* MyPlayerPawn = UGameplayStatics::GetPlayerPawn(CurrentWorld, 0);
		/*if (IsValid(MyPlayerPawn))
		{
			SetFocus(MyPlayerPawn);
		}*/
		/*if (AIbheviorTree)
		{
			RunBehaviorTree(AIbheviorTree);
		}*/
		PlayerCharacter = Cast<AShooterSampleCharacter>(MyPlayerPawn);
		
	}
	OwnCharacter = Cast<AShooterSampleCharacter>(GetPawn());
}

void AShooterSampleAI::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	/*UWorld* CurrentWorld = GetWorld();
	if (CurrentWorld)
	{
		APawn* MyPlayerPawn = UGameplayStatics::GetPlayerPawn(CurrentWorld, 0);
		if (IsValid(MyPlayerPawn))
		{
			if (LineOfSightTo(MyPlayerPawn))
			{
				SetFocus(MyPlayerPawn);
				MoveToActor(MyPlayerPawn, 100.f);
			}
			else
			{
				ClearFocus(EAIFocusPriority::Gameplay);
				StopMovement();
			}
		}
	}*/
}

void AShooterSampleAI::StartBehaviorTree(APawn* playerPawn)
{
	APawn* MyPawn = GetPawn();
	APawn* MyPlayerPawn = playerPawn;
	UWorld* CurrentWorld = GetWorld();
	if (CurrentWorld)
	{
		if (IsValid(MyPlayerPawn))
		{
			SetFocus(MyPlayerPawn);
		}
		
		if (AIbheviorTree)
		{
			RunBehaviorTree(AIbheviorTree);
		}
		UBlackboardComponent* blackboardComponent = GetBlackboardComponent();
		UE_LOG(LogTemp, Log, TEXT("Backboard debug: setting blackboard after ai run call"));
		if (blackboardComponent)
		{
			UE_LOG(LogTemp, Log, TEXT("Backboard debug: setting blackboard positions"));
			if (playerPawn)
			{
				UE_LOG(LogTemp, Log, TEXT("Backboard debug: setting blackboard PlayercurrentPos"));
				blackboardComponent->SetValueAsVector("PlayerCurrentPosition", MyPlayerPawn->GetActorLocation());
			}
			if (MyPawn)
				//InitialPosition
			{
				blackboardComponent->SetValueAsVector("InitialPosition", MyPawn->GetActorLocation());
			}
		}
		else
		{
			UE_LOG(LogTemp, Log, TEXT("Backboard debug: blackboardComponent is null"));
		}
	}
}

bool AShooterSampleAI::IsInLineOfSight(const AActor* aActor)
{
	if (IsValid(aActor))
	{
		return LineOfSightTo(aActor);
	}
	return false;
}

void AShooterSampleAI::SetFocusTo(AActor* aActor)
{
	if (IsValid(aActor))
	{
		SetFocus(aActor);
	}
}

void AShooterSampleAI::ClearFocusForced(EAIFocusPriority::Type FocusPriority)
{
	ClearFocus(FocusPriority);//EAIFocusPriority::Gameplay);
}