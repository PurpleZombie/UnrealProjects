// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CarromPlayerController.h"
#include "CameraPawn.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputAction.h"



void ACarromPlayerController::BeginPlay()
{
	UE_LOG(LogTemp, Warning, TEXT("CarromPlayerController BeginPlay"));
    Super::BeginPlay();   

    // Register the mapping context with the local player's input subsystem
    if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
        ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
    {
        if (CarromMapContextOverview)
        {
            // Priority 0 = lowest, higher numbers override lower ones
            // Useful later if you add a separate "Aim" context at priority 1
            Subsystem->AddMappingContext(CarromMapContextOverview, 0);        
        }
        
    }  
}




void ACarromPlayerController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);   

}



void ACarromPlayerController::SetupInputComponent()
{    
    //Super::SetupInputComponent(PlayerInputComponent);
    Super::SetupInputComponent();    

    UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);   

    if (!EnhancedInputComponent)
    {
        UE_LOG(LogTemp, Error, TEXT("EnhancedInputComponent is NULL; bindings will not work"));
        return;
    }
      

    if (EnhancedInputComponent)
    {
        if (CameraSwitchAction) {
            UE_LOG(LogTemp, Warning, TEXT("CameraSwitchAction is valid: %s [%p]"), *CameraSwitchAction->GetName(), CameraSwitchAction);
            EnhancedInputComponent->BindAction(CameraSwitchAction, ETriggerEvent::Started, this, &ACarromPlayerController::OnToggleCamera);
        }  
        if(CameraPanAction) {
            UE_LOG(LogTemp, Warning, TEXT("CameraPanAction is valid: %s [%p]"), *CameraPanAction->GetName(), CameraPanAction);
            EnhancedInputComponent->BindAction(CameraPanAction, ETriggerEvent::Triggered, this, &ACarromPlayerController::PanCamera);
		}
        
    }   
}


void ACarromPlayerController::SetInputContext(UInputMappingContext* NewContext, int32 Priority)
{
    if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
        ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
    {
        if (NewContext)
        {
            Subsystem->AddMappingContext(NewContext, Priority);
        }
    }
}



void ACarromPlayerController::OnToggleCamera(const FInputActionValue& Value)
{
    UE_LOG(LogTemp, Warning, TEXT("Toggle Pressed"));

    ACameraPawn* CamPawn = Cast<ACameraPawn>(GetPawn());


    if (CamPawn)
    {
        CamPawn->ToggleCameraMode();
    }
}


ACameraPawn* ACarromPlayerController::GetCarromPawn() const
{
    // GetPawn() returns the base APawn — we cast to our type
    return Cast<ACameraPawn>(GetPawn());
}


void ACarromPlayerController::SetActiveCameraMode(ECarromCameraMode NewMode, float ManualBlendTime) {
    if (ACameraPawn* CamPawn = GetCarromPawn())
    {
        CamPawn->SetCameraMode(NewMode, ManualBlendTime);
	}
}

void ACarromPlayerController::PanCamera(const FInputActionValue& Value) {
    FVector2D PanInput = Value.Get<FVector2D>();
    UE_LOG(LogTemp, Warning, TEXT("Pan Input: %s"), *PanInput.ToString());
    ACameraPawn* CamPawn = GetCarromPawn();
    if (CamPawn)
    {
        // Implement camera panning logic here, e.g. adjust camera position based on input
        // This is a placeholder and should be replaced with actual panning code
        FVector CurrentLocation = CamPawn->GetActorLocation();
        FVector PanOffset = FVector(PanInput.Y, PanInput.X, 0.f) * 10.f; // Scale pan speed as needed
        CamPawn->SetActorLocation(CurrentLocation + PanOffset);
    }
}

FVector ACarromPlayerController::OnMoveStriker(const FInputActionValue& Value)
{
    FVector2D MoveInput = Value.Get<FVector2D>();
    //UE_LOG(LogTemp, Warning, TEXT("Move Striker Input: %s"), *MoveInput.ToString());
    // Implement logic to move the striker's position based on input
    // This is a placeholder and should be replaced with actual movement code
    
    
        
    FVector MoveOffset = FVector(MoveInput.Y, MoveInput.X, 0.f) * 10.f; // Scale movement speed as needed
        
    return MoveOffset;
    
}




void ACarromPlayerController::OnTurnStateChangedPC(ETurnStates NewState)
{
    switch (NewState)
    {
    case ETurnStates::BoardOverview:
		SetInputContext(CarromMapContextOverview, 0);
        
        break;

    case ETurnStates::PlaceStriker:
		SetInputContext(CarromMapContextPlacement, 0);
        
        // Tell board to show ghost
        //GetBoard()->EnableGhostStriker();
        break;

    case ETurnStates::Aim:
		SetInputContext(CarromMapContextAim, 0);
        break;

    case ETurnStates::Flick:
        SetInputContext(CarromMapContextFlick, 0);
        //GetBoard()->DisableGhostStriker();
        break;

    default:
        break;
    }
}






/*void ACarromPlayerController::OnConfirmPlacement(const FInputActionValue& Value)
{
    if (!bStrikerPlacementActive) return;

    if (ACarromBoard* Board = GetBoard())
    {
        FVector ConfirmedPosition = Board->ConfirmGhostStriker();
        UE_LOG(LogTemp, Warning, TEXT("Striker placed at: %s"),
            *ConfirmedPosition.ToString());

        // Tell GameMode striker is placed
        if (ACarromGameModeBase* GM = GetWorld()->GetAuthGameMode<ACarromGameModeBase>())
        {
            GM->OnStrikerPlaced();
        }
    }
}

// Helper to get board reference
ACarromBoard* ACarromPlayerController::GetBoard()
{
    if (!CachedBoard)
    {
        CachedBoard = Cast<ACarromBoard>(
            UGameplayStatics::GetActorOfClass(GetWorld(), ACarromBoard::StaticClass()));
    }
    return CachedBoard;
}*/




















/*void ACarromPlayerController::PanCamera(const FInputActionValue& Value) {

}




void ACarromPlayerController::OnTurnCamera(float Value)
{
    ACarromCameraPawn* CamPawn = Cast<ACarromCameraPawn>(GetPawn());
    if (CamPawn)
    {
        CamPawn->AddYawInput(Value);
    }
}

void ACarromCameraPawn::AddYawInput(float Value)
{
    YawInput += Value * RotationSpeed;
}


void ACarromCameraPawn::AddPitchInput(float Value)
{
    PitchInput = FMath::Clamp(
        PitchInput + Value * RotationSpeed,
        -60.f,
        -10.f
    );
}
void ACarromCameraPawn::AddZoomInput(float Value)
{
    TargetArmLength = FMath::Clamp(
        TargetArmLength - Value * ZoomSpeed,
        400.f,
        1600.f
    );
}*/
