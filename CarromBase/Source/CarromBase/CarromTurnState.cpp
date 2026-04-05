// Fill out your copyright notice in the Description page of Project Settings.


#include "CarromTurnState.h"

// Sets default values for this component's properties
UCarromTurnState::UCarromTurnState()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	CurrentState = ETurnStates::GameStart;

	// ...
}


// Called when the game starts
void UCarromTurnState::BeginPlay()
{
	UE_LOG(LogTemp, Warning, TEXT("CarromTurnState BeginPlay: Initial state is %d"), (int32)CurrentState);
	Super::BeginPlay();
	//EnterState(CurrentState);

	// ...
	
}


// Called every frame
void UCarromTurnState::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UCarromTurnState::EnterState(ETurnStates NewState)
{
	UE_LOG(LogTemp, Warning, TEXT("Entering state: %d"), (int32)NewState);
    ETurnStates OldState = CurrentState;
    CurrentState = NewState;

	if (CurrentState == OldState) {
		UE_LOG(LogTemp, Warning, TEXT("Already in state: %d"), (int32)NewState);
		return;
	}

    // Clear any running timer before entering new state
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(AutoSwitchHandle);
    }
    else {
		UE_LOG(LogTemp, Error, TEXT("GetWorld() returned NULL in EnterState"));
        return;
    }

    if (OnTurnStateChanged.IsBound()) {
        OnTurnStateChanged.Broadcast(OldState, NewState);
    }
    

    UE_LOG(LogTemp, Warning, TEXT("TurnState: %d -> %d"),
        (int32)OldState, (int32)NewState);
    switch (NewState)
    {
    case ETurnStates::BoardOverview:
		UE_LOG(LogTemp, Warning, TEXT("Entered BoardOverview state; setting timer to auto-switch in %f seconds"), OverviewDuration);
        if (UWorld* World = GetWorld())
        {
            World->GetTimerManager().SetTimer(
                AutoSwitchHandle,
                [this]() { EnterState(ETurnStates::PlaceStriker); },
                OverviewDuration, false);
        }        
        break;

    case ETurnStates::PlaceStriker:
        // Tell the board to show ghost striker
		UE_LOG(LogTemp, Warning, TEXT("Entered PlaceStriker state; enabling ghost striker"));
		//EnterState(ETurnStates::Aim);


        //Board->EnableGhostStriker();
        //ActiveController->SetCameraMode(ECameraMode::Perspective);
        break;
    case ETurnStates::Aim:
        // Tell the board to show ghost striker
        UE_LOG(LogTemp, Warning, TEXT("Entered Aim state; disabling ghost striker"));
        //EnterState(ETurnStates::Flick);
        break;


    case ETurnStates::Flick:
        // Tell the striker to apply impulse
        //Board->GetStriker()->ApplyFlickImpulse(Direction, Power);
        UE_LOG(LogTemp, Warning, TEXT("Entered Flick state"));
        break;

    case ETurnStates::Resolve:
        // Wait for physics, then tell GameMode to advance turn
        //GameMode->AdvanceTurn();
        break;
    }
}



/*UWorld* UCarromTurnState::GetWorld() const
{
    // Walk up to outer (GameMode) to get the world
    if (UObject* Outer = GetOuter())
    {
        return Outer->GetWorld();
    }
    return nullptr;
}*/
