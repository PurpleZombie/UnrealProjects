// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CameraPawn.h"
#include "Camera/CameraComponent.h"
#include "TurnConfig.h"

#include "GameFramework/SpringArmComponent.h"


// Sets default values
ACameraPawn::ACameraPawn()
{
    // This MUST be first — before attaching anything else
    USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(Root);


    // Overview: directly above board center, looking straight down
    /*OverviewArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("OverviewArm"));
    OverviewArm->SetupAttachment(RootComponent);    
    OverviewArm->bDoCollisionTest = false;*/

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("OverviewCamera"));
    Camera->SetupAttachment(RootComponent);

    // Perspective: pivots around striker, sits at low angle
    /*StrikerPivotRoot = CreateDefaultSubobject<USceneComponent>(TEXT("StrikerPivotRoot"));
    StrikerPivotRoot->SetupAttachment(RootComponent);

    PerspectiveCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("PerspectiveCamera"));
    PerspectiveCamera->SetupAttachment(StrikerPivotRoot);
    PerspectiveCamera->SetRelativeLocation(AimCameraPosition); // behind & slightly above
    PerspectiveCamera->SetRelativeRotation(AimCameraRotation);

    // Start with overview active
    PerspectiveCamera->Deactivate();*/

}

// Called when the game starts or when spawned
void ACameraPawn::BeginPlay()
{
	UE_LOG(LogTemp, Warning, TEXT("CameraPawn BeginPlay"));
	Super::BeginPlay();
	SetCameraMode(ECarromCameraMode::Overview);
	
}

// Called every frame
void ACameraPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	RunCameraBlend(DeltaTime);
    

}

void ACameraPawn::RunCameraBlend(float DeltaTime){
    if (!bIsBlending) return;

    BlendAlpha += DeltaTime / BlendDuration;

    if (BlendAlpha >= 1.f)
    {
        BlendAlpha = 1.f;
        bIsBlending = false;
    }

    // Cubic ease in out
    float t = BlendAlpha;
    float Eased = t < 0.5f
        ? 4.f * t * t * t
        : 1.f - FMath::Pow(-2.f * t + 2.f, 3.f) / 2.f;

    Camera->SetRelativeLocation(
        FMath::Lerp(BlendStartPosition, BlendTargetPosition, Eased));
    Camera->SetRelativeRotation(
        FMath::Lerp(BlendStartRotation, BlendTargetRotation, Eased));
}

// Called to bind functionality to input
void ACameraPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}


void ACameraPawn::SetCameraMode(ECarromCameraMode NewMode,float BlendTime)
{
    CurrentCameraMode = NewMode;

	FVector TargetLocation = AimCameraPosition; // This could be set dynamically based on striker position or other factors
	FRotator TargetRotation = AimCameraRotation; // This could also be dynamic

    switch (CurrentCameraMode)
    {	
    case ECarromCameraMode::Overview:
        UE_LOG(LogTemp, Warning, TEXT("Camera Mode: Overview"));        
        TargetLocation=OverviewCameraPosition; // Example position for overview    
        TargetRotation=OverviewCameraRotation; // Look straight down
        break;

    case ECarromCameraMode::Placement:
        UE_LOG(LogTemp, Warning, TEXT("Camera Mode: Placement"));
        TargetLocation = AimCameraPosition; // Example position for aiming
        TargetRotation = AimCameraRotation; // Perspective angle          
        break;

    case ECarromCameraMode::Aim:
        UE_LOG(LogTemp, Warning, TEXT("Camera Mode: Aim"));        
        TargetLocation = AimCameraPosition; // Example position for aiming
        TargetRotation = AimCameraRotation; // Perspective angle               
        
        break;

    case ECarromCameraMode::ShotFollow:
        UE_LOG(LogTemp, Warning, TEXT("Camera Mode: ShotFollow"));
        break;
    }
    if(BlendTime>=0.f){
        StartCameraBlend(TargetLocation, TargetRotation, BlendTime);
    } else {
		bIsBlending = false;
        Camera->SetRelativeLocation(TargetLocation);
        Camera->SetRelativeRotation(TargetRotation);
    }
    //Cast<ACarromPlayerController>(GetController())->OnCameraModeChanged(CurrentCameraMode);
}


void ACameraPawn::ToggleCameraMode()
{
    if (CurrentCameraMode == ECarromCameraMode::Overview)
    {
        SetCameraMode(ECarromCameraMode::Aim);
    }
    else
    {
        SetCameraMode(ECarromCameraMode::Overview);
    }
}


void ACameraPawn::OnStrikerPlaced(FVector StrikerWorldLocation)
{
    // Snap pivot root to striker so camera orbits around it
    StrikerPivotRoot->SetWorldLocation(StrikerWorldLocation);
}

void ACameraPawn::StartCameraBlend(FVector TargetPos, FRotator TargetRot, float Duration)
{
    BlendStartPosition = Camera->GetRelativeLocation();
    BlendStartRotation = Camera->GetRelativeRotation();
    BlendTargetPosition = TargetPos;
    BlendTargetRotation = TargetRot;
    BlendDuration = Duration;
    BlendAlpha = 0.f;
    bIsBlending = true;
}