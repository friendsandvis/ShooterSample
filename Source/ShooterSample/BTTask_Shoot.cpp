// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_Shoot.h"
#include "ShooterSampleAI.h"
#include "ShooterSampleCharacter.h"

EBTNodeResult::Type UBTTask_Shoot::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);
	AAIController* AIController = OwnerComp.GetAIOwner();
	UBlackboardComponent* ownBlackboardComponent = OwnerComp.GetBlackboardComponent();
	AShooterSampleAI* ShooterAIController = Cast<AShooterSampleAI>(AIController);
	AShooterSampleCharacter*  PlayerChar = ShooterAIController->GetPlayerCharacter();
	AShooterSampleCharacter* OwnerChar = ShooterAIController->GetOwnerCharacter();
	if (OwnerChar && PlayerChar && PlayerChar->ISAlive)
	{
		OwnerChar->Shoot();
		return EBTNodeResult::Succeeded;
	}
	return EBTNodeResult::Failed;
}

UBTTask_Shoot::UBTTask_Shoot()
{
	NodeName = TEXT("Shoot Player");
}