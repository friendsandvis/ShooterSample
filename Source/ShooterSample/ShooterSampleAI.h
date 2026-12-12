// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "ShooterSampleAI.generated.h"

/**
 * 
 */
extern class AShooterSampleCharacter;
UCLASS()
class SHOOTERSAMPLE_API AShooterSampleAI : public AAIController
{
	GENERATED_BODY()
public:
	void Tick(float DeltaTime) override;
	void StartBehaviorTree(APawn* playerPawn);
	bool IsInLineOfSight(const AActor* aActor);
	void SetFocusTo(AActor* aActor);
	void ClearFocusForced(EAIFocusPriority::Type FocusPriority = EAIFocusPriority::Gameplay);
	AShooterSampleCharacter* GetPlayerCharacter() const { return PlayerCharacter; }
	AShooterSampleCharacter* GetOwnerCharacter() const { return OwnCharacter; }
protected:
	UPROPERTY(EditAnywhere)
	UBehaviorTree* AIbheviorTree;
	AShooterSampleCharacter* PlayerCharacter;
	AShooterSampleCharacter* OwnCharacter;
	virtual void BeginPlay() override;
};
