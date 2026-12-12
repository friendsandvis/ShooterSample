// Copyright Epic Games, Inc. All Rights Reserved.

#include "ShooterSampleCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "ShooterSample.h"
#include"ShooterSamplePlayerController.h"
#include"ShooterGun.h"

AShooterSampleCharacter::AShooterSampleCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

void AShooterSampleCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AShooterSampleCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AShooterSampleCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AShooterSampleCharacter::Look);

		//shoot
		EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Started, this, &AShooterSampleCharacter::OnShoot);

		//aim
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &AShooterSampleCharacter::OnAimStart);
	}
	else
	{
		UE_LOG(LogShooterSample, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AShooterSampleCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void AShooterSampleCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AShooterSampleCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void AShooterSampleCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AShooterSampleCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void AShooterSampleCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}

void AShooterSampleCharacter::OnShoot()//(const FInputActionValue& Value)
{
	if (Gun)
	{
		Gun->TriggerPressed();
	}
}

void AShooterSampleCharacter::OnAimStart(const FInputActionValue& Value)
{
	UE_LOG(LogTemp, Log, TEXT("aim start"));
}

void AShooterSampleCharacter::BeginPlay()
{
	Super::BeginPlay();
	UWorld* world = GetWorld();
	//hide mesh gu(default via bone then spawn wanted gun and attach via bone socket.
	USkeletalMeshComponent* ownMesh = this->GetMesh();
	if (ownMesh)
	{
		ownMesh->HideBoneByName(TEXT("weapon_r"), EPhysBodyOp::PBO_None);
	}
	if (world)
	{
		Gun = world->SpawnActor<AShooterGun>(GunClass);
		Gun->SetOwner(this);
		Gun->SetOwnerCharacter(this);
		Gun->AttachToComponent(ownMesh, FAttachmentTransformRules::KeepRelativeTransform, TEXT("weaponSocket"));
	}
	CurrentHealth = maxHealth;
	ISAlive = true;
	UpdateHealthHUD();
	OnTakeAnyDamage.AddDynamic(this, &AShooterSampleCharacter::DamageTaken);
}

void AShooterSampleCharacter::DamageTaken(AActor* DamagedActor, float Damage, const class UDamageType* DamageType, class AController* InstigatedBy, AActor* DamageCauser)
{
	if (CurrentHealth > 0.0f)
	{
		CurrentHealth -= Damage;
	}
	if (CurrentHealth <= 0.0f)
	{
		CurrentHealth = 0.0f;
		UE_LOG(LogTemp, Log, TEXT("shooterCharacter died"));
		ISAlive = false;
		DetachFromControllerPendingDestroy();
	}
	UE_LOG(LogTemp, Log, TEXT("Damage taken by shooterCharacter"));
	UpdateHealthHUD();
}

void AShooterSampleCharacter::UpdateHealthHUD()
{
	float healthFactor = CurrentHealth / maxHealth;
	AController* controller = GetController();
	AShooterSamplePlayerController* playerController = Cast<AShooterSamplePlayerController>(controller);
	if (playerController)
	{
		playerController->UpdateHUDHealth(healthFactor);
	}
}