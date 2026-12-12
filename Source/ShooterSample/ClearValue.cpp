// Fill out your copyright notice in the Description page of Project Settings.


#include "ClearValue.h"
#include "BehaviorTree/BlackboardComponent.h"
UClearValue::UClearValue()
{
	NodeName = TEXT("Clear Value");
}
EBTNodeResult::Type UClearValue::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);
	AAIController* AIController = OwnerComp.GetAIOwner();
	UBlackboardComponent* ownBlackboardComponent = OwnerComp.GetBlackboardComponent();
	ownBlackboardComponent->ClearValue(GetSelectedBlackboardKey());
	return EBTNodeResult::Succeeded;
}