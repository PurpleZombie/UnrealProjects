// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Item_new.h"

// Sets default values
AItem_new::AItem_new()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AItem_new::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Warning, TEXT("potato display"));
	if (GEngine) {
		GEngine->AddOnScreenDebugMessage(1, 60.f, FColor::Cyan, FString("potaot on screen"));
	}
	
}

// Called every frame
void AItem_new::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UE_LOG(LogTemp, Warning, TEXT("Delta Time: %f",DeltaTime));

}

