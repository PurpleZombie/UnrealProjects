// Fill out your copyright notice in the Description page of Project Settings.


#include "CarromCoin.h"

// Sets default values
ACarromCoin::ACarromCoin()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	CoinMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CoinMesh"));
	CoinMesh->SetupAttachment(RootComponent);

}

// Called when the game starts or when spawned
void ACarromCoin::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACarromCoin::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

