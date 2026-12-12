// Fill out your copyright notice in the Description page of Project Settings.


#include "ShooterGun.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include"Kismet/GameplayStatics.h"
// Sets default values
AShooterGun::AShooterGun()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	RootCompo = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	GunFireFX = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NiagaraCompo"));
	SetRootComponent(RootCompo);
	Mesh->SetupAttachment(RootCompo);
	GunFireFX->SetupAttachment(Mesh);

}

// Called when the game starts or when spawned
void AShooterGun::BeginPlay()
{
	Super::BeginPlay();
	GunFireFX->Deactivate();
	
}

// Called every frame
void AShooterGun::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AShooterGun::TriggerPressed()
{
	GunFireFX->Activate(true);
	AController* CharController = (OwnerCharacter->Controller);
	if (CharController)
	{
		FVector POVLoc;
		FRotator POVRot;
		CharController->GetPlayerViewPoint(POVLoc, POVRot);
		//DrawDebugCamera(GetWorld(), POVLoc, POVRot, 45.0f, 2.0f, FColor::Red,true, 2.0f);
		UWorld* world = GetWorld();
		if (world)
		{
			FHitResult HitResult;
			FVector startPos = POVLoc;
			FVector endPos = startPos + (POVRot.Vector() * Range);
			FCollisionQueryParams gunTraceColParams;
			gunTraceColParams.AddIgnoredActor(this);
			gunTraceColParams.AddIgnoredActor(GetOwner());
			bool didHit = world->LineTraceSingleByChannel(HitResult, POVLoc, endPos, ECC_GameTraceChannel2, gunTraceColParams);
			if (didHit)
			{
				UE_LOG(LogTemp, Log, TEXT("shoot debug:::shoot Hit Something"));
				//DrawDebugSphere(world, HitResult.ImpactPoint, 5.0f, 16, FColor::Red, false, 20.0f);
				UNiagaraFunctionLibrary::SpawnSystemAtLocation(world, GunHitFx, HitResult.ImpactPoint, HitResult.ImpactPoint.Rotation());
				AActor* hitActor = HitResult.GetActor();
				if (hitActor)
				{
				
					UGameplayStatics::ApplyDamage(hitActor, DamageValue, OwnerCharacter->GetController(), this, UDamageType::StaticClass());
				}
			}
			else
			{
				UE_LOG(LogTemp, Log, TEXT("shoot debug:::shoot Hit missed"));
			}
		}
	}
	//UE_LOG(LogTemp, Log, TEXT("shoot start"));
	
}

