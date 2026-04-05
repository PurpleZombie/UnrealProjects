// Fill out your copyright notice in the Description page of Project Settings.


#include "CubeSpawner.h"

// Sets default values
ACubeSpawner::ACubeSpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACubeSpawner::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACubeSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACubeSpawner::SpawnCube()
{
    if (ActorToSpawn == nullptr) return;

    FActorSpawnParameters Params;
    Params.Owner = this;

    FVector SpawnLocation = GetActorLocation() + GetActorForwardVector() * SpawnDistance;
    FRotator SpawnRotation = GetActorRotation();

    GetWorld()->SpawnActor<AActor>(ActorToSpawn, SpawnLocation, SpawnRotation, Params);
}