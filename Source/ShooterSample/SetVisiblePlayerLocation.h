// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "SetVisiblePlayerLocation.generated.h"

/**
 * 
 */
UCLASS()
class SHOOTERSAMPLE_API USetVisiblePlayerLocation : public UBTService_BlackboardBase
{
	GENERATED_BODY()
public:
	USetVisiblePlayerLocation();
protected:
	void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds);
};
