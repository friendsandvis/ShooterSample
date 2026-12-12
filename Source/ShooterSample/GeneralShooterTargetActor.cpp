// Fill out your copyright notice in the Description page of Project Settings.


#include "GeneralShooterTargetActor.h"

// Sets default values
AGeneralShooterTargetActor::AGeneralShooterTargetActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AGeneralShooterTargetActor::BeginPlay()
{
	Super::BeginPlay();
	OnTakeAnyDamage.AddDynamic(this, &AGeneralShooterTargetActor::DamageTaken);
}

// Called every frame
void AGeneralShooterTargetActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AGeneralShooterTargetActor::DamageTaken(AActor* DamagedActor, float Damage, const class UDamageType* DamageType, class AController* InstigatedBy, AActor* DamageCauser)
{
	UE_LOG(LogTemp, Log, TEXT("Damage taken by TargetActor"));
}

