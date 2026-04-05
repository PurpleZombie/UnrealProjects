// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor1.h"
#include "Engine/Engine.h" 

// Sets default values
AMyActor1::AMyActor1()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	CubeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CubeMesh"));
	RootComponent = CubeMesh;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(
		TEXT("/Engine/BasicShapes/Cube.Cube"));

	if (CubeAsset.Succeeded())
	{
		CubeMesh->SetStaticMesh(CubeAsset.Object);
	}

}

// Called when the game starts or when spawned
void AMyActor1::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMyActor1::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	FRotator NewRotation = GetActorRotation();
	NewRotation.Yaw += RotationSpeed * DeltaTime;
	NewRotation.Roll += RotationSpeed * DeltaTime;
	
	SetActorRotation(NewRotation);
		

	// Calculate movement
	FVector NewLocation = GetActorLocation();
	NewLocation.X += TranslationSpeed * DeltaTime;  // Move along X axis

	// Apply movement
	SetActorLocation(NewLocation);

	/*GEngine->AddOnScreenDebugMessage(
		-1,              // Key (-1 = always add)
		0.0f,            // Display time (0 = one frame)
		FColor::Red,     // Text color
		TEXT("MyActor is ticking!")
	);*/

}

