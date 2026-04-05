// Fill out your copyright notice in the Description page of Project Settings.


#include "GhostStriker.h"

// Sets default values
AGhostStriker::AGhostStriker()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
    GhostStrikerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GhostStrikerMesh"));
    SetRootComponent(GhostStrikerMesh);

    // No collision — ghost only, passes through coins
    GhostStrikerMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    // Semi transparent material assigned in Blueprint
    GhostStrikerMesh->SetVisibility(false);


}

// Called when the game starts or when spawned
void AGhostStriker::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AGhostStriker::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AGhostStriker::MoveTo(FVector NewLocation)
{
    // Clamp to strike zone before moving
    FVector Clamped = ClampToStrikeZone(NewLocation);
    SetActorLocation(Clamped);
}

FVector AGhostStriker::ConfirmPlacement()
{
    // Return current position — this becomes the real striker position
    return GetActorLocation();
}

void AGhostStriker::SetVisible(bool bVisible)
{
    GhostStrikerMesh->SetVisibility(bVisible);
}

bool AGhostStriker::IsInStrikeZone() const
{
    FVector Current = GetActorLocation();
    float Distance = FMath::Abs(Current.Y - ZoneCenter.Y);
    return Distance <= ZoneHalfWidth;
}

FVector AGhostStriker::ClampToStrikeZone(FVector RawLocation) const
{
    // Keep X and Z fixed to board surface
    // Only allow movement along Y axis within zone
    return FVector(ZoneCenter.X,FMath::Clamp(RawLocation.Y, ZoneCenter.Y - ZoneHalfWidth, ZoneCenter.Y + ZoneHalfWidth),RawLocation.Z);
}