// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GhostStriker.generated.h"

UCLASS()
class CARROMBASE_API AGhostStriker : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGhostStriker();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	void MoveTo(FVector NewLocation);
	FVector ConfirmPlacement();
	void SetVisible(bool bVisible);
	bool IsInStrikeZone() const;

private:
	UPROPERTY(VisibleAnywhere, Category = "Striker")
	UStaticMeshComponent* GhostStrikerMesh;

	// The legal zone the striker must stay within
	UPROPERTY(EditDefaultsOnly, Category = "Striker|Zone")
	FVector ZoneCenter = FVector(0.f, 0.f, 0.f);

	UPROPERTY(EditDefaultsOnly, Category = "Striker|Zone")
	float ZoneHalfWidth = 100.f;

	FVector ClampToStrikeZone(FVector RawLocation) const;

};
