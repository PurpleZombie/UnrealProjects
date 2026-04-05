// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "TurnConfig.h"

#include "CameraPawn.generated.h"


class USpringArmComponent;
class UCameraComponent;

UCLASS()
class CARROMBASE_API ACameraPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ACameraPawn();
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
		

	UPROPERTY(VisibleAnywhere, Category = "Cameras")
	UCameraComponent* Camera;
	

	// Scene component that sits AT the striker position
	// PerspectiveCamera attaches here so it pivots with the striker	

	UPROPERTY(VisibleAnywhere, Category = "Cameras")
	USceneComponent* StrikerPivotRoot;

	UPROPERTY(EditAnywhere, Category = "Camera|Overview")
	FVector OverviewCameraPosition = FVector(-200.f, 0.f, -300.f);

	UPROPERTY(EditAnywhere, Category = "Camera|Overview")
	FRotator OverviewCameraRotation = FRotator(-90.f, 0.f, 0.f);

	UPROPERTY(EditAnywhere, Category = "Camera|Aim")
	FVector AimCameraPosition = FVector(-280.f, 0.f, -350.f);

	UPROPERTY(EditAnywhere, Category = "Camera|Aim")
	FRotator AimCameraRotation = FRotator(-15.f, 0.f, 0.f);




	UFUNCTION(BlueprintCallable)
	void SetCameraMode(ECarromCameraMode NewMode, float BlendTime = 1.f);

	UFUNCTION(BlueprintCallable)
	void ToggleCameraMode();

	void OnStrikerPlaced(FVector StrikerWorldLocation);


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	ECarromCameraMode CurrentCameraMode;

private:
	float BlendAlpha = 0.f;
	float BlendDuration = 1.f;
	bool bIsBlending = false;
	FVector BlendStartPosition;
	FVector BlendTargetPosition;
	FRotator BlendStartRotation;
	FRotator BlendTargetRotation;

	void StartCameraBlend(FVector TargetPos, FRotator TargetRot, float Duration);
	void RunCameraBlend(float DeltaTime);
};

	


