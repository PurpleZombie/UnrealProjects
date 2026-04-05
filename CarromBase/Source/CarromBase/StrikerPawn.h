// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"

#include "StrikerPawn.generated.h"

class UInputAction;
class UInputMappingContext;



struct FInputActionValue;

UCLASS()
class CARROMBASE_API AStrikerPawn : public APawn
{
	GENERATED_BODY()
	

public:
	// Sets default values for this pawn's properties
	AStrikerPawn();
	
	virtual void Tick(float DeltaTime) override;		
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void FlickStrik(const FInputActionValue& Value);
	


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	//void FlickStrik(const FInputActionValue& Value);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mesh")
	UStaticMeshComponent* StrikerMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flick")
	UInputAction* FlickStriker;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flick")
	UInputMappingContext* StrikerMapContext;

	// Flick tuning
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flick")
	float FlickStrengthMultiplier;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flick")
	float FlickMinStrength;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flick")
	float FlickMaxStrength;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flick")
	bool bFlickDebug;

	// last flick for debugging / gameplay use
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Flick")
	FVector2D LastFlickVector;

private:	
	
	/*UPROPERTY(VisibleAnywhere)
	USpringArmComponent* CameraBoom;*/
	/*bool bIsTopCameraActive;

	UPROPERTY(VisibleAnywhere)
	UCameraComponent* TopCamera;

	UPROPERTY(VisibleAnywhere)
	UCameraComponent* PerspectiveCamera;*/

	

};
