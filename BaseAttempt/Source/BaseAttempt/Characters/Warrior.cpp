// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/Warrior.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Components/InputComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

// Sets default values
AWarrior::AWarrior()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	TurnRate = 10.f;
	

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm Component"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 300.f;
	//CameraBoom->bUsePawnControlRotation = true;

	
	//bOrientRotationToMovement = false;



	ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera Component"));
	ViewCamera->SetupAttachment(CameraBoom);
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
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AWarrior::JumpWar);
	}
}

void AWarrior::MoveWar(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	FRotator ControlRot = GetControlRotation();
	FRotator YawRot(0, ControlRot.Yaw, 0);
	FVector Forward = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
	FVector ForwardDir = GetActorForwardVector();
	


	UE_LOG(LogTemp, Warning, TEXT("Move Pawn X: %f Y: %f"), MovementVector.X, MovementVector.Y);
	if (Controller)
	{
		if (MovementVector.Y != 0.f)
		{
			//SetActorRotation(Forward.Rotation());
			SetActorRotation(TurnRateCalc());
			//AddMovementInput(Forward * MovementVector.Y);
			AddMovementInput(ForwardDir * MovementVector.Y);
			
		}
		if (MovementVector.X != 0.f)
		{
			AddMovementInput(GetActorRightVector() * MovementVector.X);
		}
	}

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

FRotator AWarrior::TurnRateCalc() {
	if (Controller) {		
		FRotator TargetRot = GetControlRotation();
		TargetRot.Pitch = 0.f;
		TargetRot.Roll = 0.f;
		FRotator CurrentRot = GetActorRotation();
		FRotator NewRot = FMath::RInterpTo(CurrentRot, TargetRot, GetWorld()->GetDeltaSeconds(), TurnRate);
		return NewRot;

	}
	return FRotator::ZeroRotator;
	

}

void AWarrior::JumpWar(const FInputActionValue& Value) {
	if (Controller) {
		Jump();
	}
}