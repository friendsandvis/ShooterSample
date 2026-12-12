// Fill out your copyright notice in the Description page of Project Settings.


#include "SetPlayerLocation.h"
#include "ShooterSampleAI.h"
#include "Kismet/GameplayStatics.h"
#include "BehaviorTree/BlackboardComponent.h"

USetPlayerLocation::USetPlayerLocation()
{
	NodeName = TEXT("Set Player Location");
}
void USetPlayerLocation::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	AAIController* AIController = OwnerComp.GetAIOwner();
	UBlackboardComponent* ownBlackboardComponent = OwnerComp.GetBlackboardComponent();
	AShooterSampleAI* ShooterAIController = Cast<AShooterSampleAI>(AIController);
	APawn* MyPlayerPawn = nullptr;
	UWorld* CurrentWorld = GetWorld();
	if (CurrentWorld)
	{
		MyPlayerPawn = UGameplayStatics::GetPlayerPawn(CurrentWorld, 0);
	}
	if (ShooterAIController && IsValid(MyPlayerPawn))
	{
		ownBlackboardComponent->SetValueAsVector(GetSelectedBlackboardKey(), MyPlayerPawn->GetActorLocation());
	}
}