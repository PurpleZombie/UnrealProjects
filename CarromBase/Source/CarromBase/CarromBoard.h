// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GhostStriker.h"
#include "TurnConfig.h"

#include "CarromBoard.generated.h"

UCLASS()
class CARROMBASE_API ACarromBoard : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ACarromBoard();
	void EnableGhostStriker();
	void DisableGhostStriker();
	void MoveGhostStriker(FVector BoardPosition);
	FVector ConfirmGhostStriker();
	void OnTurnStateChanged(ETurnStates NewState);
	void SetGhostStrikerLocation(FVector NewLocation);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY()
	AGhostStriker* GhostStriker;

	// Class to spawn — assign BP_StrikerGhost in editor
	UPROPERTY(EditDefaultsOnly, Category = "Striker")
	TSubclassOf<AGhostStriker> GhostStrikerClass;

	UPROPERTY(VisibleAnywhere, Category = "Board")
	UStaticMeshComponent* BoardMesh;
};
