// Fill out your copyright notice in the Description page of Project Settings.

#include "CarromBoard.h"
#include "TurnConfig.h"


// Sets default values
ACarromBoard::ACarromBoard()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create the board mesh component
	BoardMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoardMesh"));
	SetRootComponent(BoardMesh);
}

// Called when the game starts or when spawned
void ACarromBoard::BeginPlay()
{
	Super::BeginPlay();
    // Spawn ghost striker — hidden until PlaceStriker state
    if (GhostStrikerClass)
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride =
            ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        GhostStriker = GetWorld()->SpawnActor<AGhostStriker>(
            GhostStrikerClass,
            FVector::ZeroVector,
            FRotator::ZeroRotator,
            Params);

        if (GhostStriker)
        {
            GhostStriker->SetVisible(false);
            UE_LOG(LogTemp, Warning, TEXT("GhostStriker spawned"));
        }
    }


}

// Called every frame
void ACarromBoard::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACarromBoard::EnableGhostStriker()
{
    if (GhostStriker)
    {
        GhostStriker->SetVisible(true);
        UE_LOG(LogTemp, Warning, TEXT("GhostStriker enabled"));
    }
}

void ACarromBoard::DisableGhostStriker()
{
    if (GhostStriker)
    {
        GhostStriker->SetVisible(false);
        UE_LOG(LogTemp, Warning, TEXT("GhostStriker disabled"));
    }
}

void ACarromBoard::MoveGhostStriker(FVector BoardPosition)
{
    if (GhostStriker)
    {
        GhostStriker->MoveTo(BoardPosition);
    }
}

FVector ACarromBoard::ConfirmGhostStriker()
{
    if (GhostStriker)
    {
        return GhostStriker->ConfirmPlacement();
    }
    return FVector::ZeroVector;
}

void ACarromBoard::SetGhostStrikerLocation(FVector NewLocation)
{
    if (GhostStriker)
    {
        GhostStriker->SetActorLocation(NewLocation);
    }
}


void ACarromBoard::OnTurnStateChanged(ETurnStates NewState) {
    switch (NewState)
    {
    case ETurnStates::BoardOverview:
        
        break;
    case ETurnStates::PlaceStriker:
		SetGhostStrikerLocation(FVector(0.f,0.f,20.f)); // Reset ghost striker position

        EnableGhostStriker();

        break;
    case ETurnStates::Aim:
        ACarromBoard::DisableGhostStriker();
        break;
    case ETurnStates::Flick:        
        break;
    default:
        break;
		}
}