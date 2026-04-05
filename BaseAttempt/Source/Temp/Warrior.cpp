// Fill out your copyright notice in the Description page of Project Settings.


#pragma once

#include "Characters/Warrior.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Components/InputComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "InputAction.h"
//#include "RotationMatrix.h"




// Sets default values
AWarrior::AWarrior()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;



	ViewCameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("War Spring Arm Component"));
	ViewCameraBoom->SetupAttachment(GetRootComponent());
	ViewCameraBoom->TargetArmLength = 300.f;
	ViewCameraBoom->bUsePawnControlRotation = true;


	WarriorCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera Boom Component"));
	WarriorCamera->SetupAttachment(ViewCameraBoom);

	/*bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;*/

	AutoPossessPlayer = EAutoReceiveInput::Player0;
	//FloatingMovementComponent = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("Floating Pawn Movement Component"));

}

// Called when the game starts or when spawned
void AWarrior::BeginPlay()
{
	Super::BeginPlay();
	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (PlayerController && WarMappingContext)
	{
		// Add Input Mapping Context
		UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());
		if (Subsystem)
		{
			Subsystem->AddMappingContext(WarMappingContext, 100);
		}
	}
	
}

// Called every frame
void AWarrior::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AWarrior::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInputComponent)
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AWarrior::MoveWar);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AWarrior::LookWar);
	}

}

void AWarrior::MoveWar(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();
	UE_LOG(LogTemp, Warning, TEXT("Move Pawn X: %f Y: %f"), MovementVector.X, MovementVector.Y);


	//FVector LookAxisVectorY = GetControllerVector();

	if (Controller)
	{
		if (MovementVector.Y != 0.f)
		{
			//AddMovementInput(LookAxisVectorY * MovementVector.Y);
			AddMovementInput(GetActorForwardVector() * MovementVector.Y);
		}
		if (MovementVector.X != 0.f)
		{
			AddMovementInput(GetActorRightVector() * MovementVector.X);
		}
	}

}

FVector AWarrior::GetControllerVector()
{	
	FVector ForwardVector = FVector::ZeroVector;
	if (Controller)
	{
		const FRotator ControlRotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, ControlRotation.Yaw, 0);

		ForwardVector = FRotationMatrix(ControlRotation).GetUnitAxis(EAxis::X);
		FVector RightVector = FRotationMatrix(ControlRotation).GetUnitAxis(EAxis::Y);
	}
	return ForwardVector;
}

void AWarrior::LookWar(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	UE_LOG(LogTemp, Warning, TEXT("Look Pawn X: %f Y: %f"), LookAxisVector.X, LookAxisVector.Y);
	if (Controller)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(-LookAxisVector.Y);
	}
}