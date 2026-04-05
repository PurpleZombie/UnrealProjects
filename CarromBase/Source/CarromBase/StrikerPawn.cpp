// Fill out your copyright notice in the Description page of Project Settings.


#include "StrikerPawn.h"
#include "Components/InputComponent.h"
#include "EnhancedInputComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"


// Sets default values
AStrikerPawn::AStrikerPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	StrikerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StrikerMesh"));
	StrikerMesh->SetupAttachment(RootComponent);

	// Flick defaults
	FlickStrengthMultiplier = 1000.0f;
	FlickMinStrength = 50.0f;
	FlickMaxStrength = 3000.0f;
	bFlickDebug = true;
	LastFlickVector = FVector2D::ZeroVector;

	/*CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm Component"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 300.f;*/
	
	//TopCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera Component"));
	//TopCamera->SetRelativeLocation(FVector(0.f, 0.f, 500.f));
	//ViewCamera->SetupAttachment(GetRootComponent());


}

// Called when the game starts or when spawned
void AStrikerPawn::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (PlayerController && StrikerMapContext)
	{
		// Add Input Mapping Context
		UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());
		if (Subsystem)
		{
			Subsystem->AddMappingContext(StrikerMapContext, 100);
		}
	}
	
}

// Called every frame
void AStrikerPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AStrikerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInputComponent)
	{
		EnhancedInputComponent->BindAction(FlickStriker, ETriggerEvent::Triggered, this, &AStrikerPawn::FlickStrik);
		
	}

}


void AStrikerPawn::FlickStrik(const FInputActionValue& Value)
{
	bool FlickVector = Value.Get<bool>();
	UE_LOG(LogTemp, Warning, TEXT("Flick Striker X: %d"), FlickVector);
}
