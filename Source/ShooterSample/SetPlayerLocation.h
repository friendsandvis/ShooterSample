// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "SetPlayerLocation.generated.h"

/**
 * 
 */
UCLASS()
class SHOOTERSAMPLE_API USetPlayerLocation : public UBTService_BlackboardBase
{
	GENERATED_BODY()
public:
	USetPlayerLocation();
protected:
	void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds);
};
