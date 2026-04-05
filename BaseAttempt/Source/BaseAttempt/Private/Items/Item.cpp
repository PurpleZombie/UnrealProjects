// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Item.h"
#include "CustomHeaders/DebugMacros.h"
#include "BaseAttempt.h"

#define THIRTY 30


// Sets default values
AItem::AItem()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	ItemMesh=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMeshComponent"));
	RootComponent = ItemMesh;
}

// Called when the game starts or when spawned
void AItem::BeginPlay()
{
	Super::BeginPlay();
	if(GEngine)
	{
		GEngine->AddOnScreenDebugMessage(1, 60.f, FColor::Yellow, TEXT("Potato Spawned"));
	}
	
	UWorld* World = GetWorld();
	

	/*SetActorLocation(FVector(100.f, 100.f, 500.f));
	SetActorRotation(FRotator(0.f, THIRTY, 0.f));
	FVector WorldLocation = GetActorLocation();
	FVector ForwardVector = GetActorForwardVector();

	

	DRAW_SPHERE_COLOR(WorldLocation, Cyan);
	//DRAW_LINE(WorldLocation, WorldLocation + ForwardVector * 100.f);
	//DRAW_POINT(WorldLocation + ForwardVector * 100.f);
	DRAW_VECTOR(WorldLocation, WorldLocation + ForwardVector * 100.f);*/
}

// Called every frame
void AItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	FVector CurLocation = GetActorLocation();
	FVector ForwardVector = GetActorForwardVector();
	float moveSpeed = 0.25f;
	runningTime += DeltaTime;
	//float deltaZ = FMath::Sin(runningTime*5.f) * Amplitude;
	float deltaZ = FMath::Sin(runningTime * Time_constant) * Amplitude;


	SetActorLocation(CurLocation +FVector(0.f, 0.f, deltaZ));
	AddActorWorldRotation(FRotator(0.f, THIRTY * DeltaTime, 0.f));
	CurLocation = GetActorLocation();

	

}

