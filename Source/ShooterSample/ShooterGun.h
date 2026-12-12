// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "ShooterGun.generated.h"
class ACharacter;
UCLASS()
class SHOOTERSAMPLE_API AShooterGun : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AShooterGun();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void TriggerPressed();
	void SetOwnerCharacter(ACharacter* Ownercharacter)
	{
		OwnerCharacter = Ownercharacter;
	}
protected:
	UPROPERTY(VisibleAnywhere)
	USceneComponent* RootCompo;
	UPROPERTY(VisibleAnywhere)
	USkeletalMeshComponent* Mesh;
	ACharacter* OwnerCharacter;
	UPROPERTY(EditAnywhere)
	float Range = 100.0f;
	UPROPERTY(VisibleAnywhere)
	UNiagaraComponent* GunFireFX;

	UPROPERTY(EditAnywhere)
	UNiagaraSystem* GunHitFx;
	UPROPERTY(EditAnywhere)
	float DamageValue = 50.0f;
};
