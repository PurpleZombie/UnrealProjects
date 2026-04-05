// Fill out your copyright notice in the Description page of Project Settings.


#include "CarromGameModeBase.h"
#include "CarromTurnState.h"
#include  "CameraPawn.h"
#include "CarromGameStateBase.h"
#include "CarromPlayerController.h"
#include "GameFramework/PlayerState.h"
#include <Kismet/GameplayStatics.h>





ACarromGameModeBase::ACarromGameModeBase()
{
    UE_LOG(LogTemp, Warning, TEXT("CarromGameModeBase Constructor"));
    // Assign all classes here — no reliance on Blueprint Details panel
    PlayerControllerClass = ACarromPlayerController::StaticClass();
    
    GameStateClass = ACarromGameStateBase::StaticClass();
    DefaultPawnClass = ACameraPawn::StaticClass();

    TurnState = CreateDefaultSubobject<UCarromTurnState>(TEXT("TurnState"));
    
}

void ACarromGameModeBase::BeginPlay()
{
	UE_LOG(LogTemp, Warning, TEXT("CarromGameModeBase BeginPlay"));
    Super::BeginPlay();

    Board = Cast<ACarromBoard>(UGameplayStatics::GetActorOfClass(GetWorld(), ACarromBoard::StaticClass()));
    if (!Board)
    {
        UE_LOG(LogTemp, Error, TEXT("Board not found — did you place BP_CarromBoard in the level?"));
        return;
    }
    UE_LOG(LogTemp, Warning, TEXT("Board found: %s"), *Board->GetName());

    
    ACarromPlayerController* Player1Controller = Cast<ACarromPlayerController>(GetWorld()->GetFirstPlayerController());
    if (!Player1Controller) {
        UE_LOG(LogTemp, Error, TEXT("Failed to get PlayerController in OnTurnStateChanged"));
        return;
    }
    
}

void ACarromGameModeBase::HandleMatchHasStarted()
{
    Super::HandleMatchHasStarted();

    UE_LOG(LogTemp, Warning, TEXT("HandleMatchHasStarted called"));

    
    if (TurnState)
    {
        UE_LOG(LogTemp, Warning, TEXT("Turn State ready"));        
    }
    else {
		UE_LOG(LogTemp, Error, TEXT("TurnState is NULL"));
        return;
    }
    // Bind BEFORE calling EnterState
    // so the first broadcast has a listener
    TurnState->OnTurnStateChanged.AddDynamic(
        this, &ACarromGameModeBase::OnTurnStateChanged);
    

    // Kick off the first turn
    TurnState->EnterState(ETurnStates::BoardOverview);
    
}

void ACarromGameModeBase::AdvanceTurn()
{
}

void ACarromGameModeBase::CheckWinCondition()
{
}   

void ACarromGameModeBase::OnPocketScored(APlayerController* ScoringPlayer)
{
}

void ACarromGameModeBase::OnStrikerPlaced()
{
}

void ACarromGameModeBase::OnFlickConfirmed(FVector Direction, float Power)
{
}

void ACarromGameModeBase::OnPhysicsResolved()
{
}

void ACarromGameModeBase::OnTurnStateChanged(ETurnStates OldState, ETurnStates NewState)
{
    UE_LOG(LogTemp, Warning, TEXT("GameMode received turn state change: %d -> %d"), (int32)OldState, (int32)NewState);
    // Respond to turn state changes if needed (e.g. update UI, enforce rules)

    ACarromPlayerController* PC = Cast<ACarromPlayerController>(GetWorld()->GetFirstPlayerController());   

    if (!PC) {
        UE_LOG(LogTemp, Error, TEXT("Failed to get PlayerController in OnTurnStateChanged"));
        return;
    }
    if(!Board)
    {
        UE_LOG(LogTemp, Error, TEXT("Board reference is NULL in OnTurnStateChanged"));
        return;
	}
    
    switch(NewState)
    {	case ETurnStates::BoardOverview:
            // Maybe update UI to show overview info
		    PC->SetActiveCameraMode(ECarromCameraMode::Overview);				
		    break;
        case ETurnStates::PlaceStriker:
			// Maybe enable UI for placing striker
			PC->SetActiveCameraMode(ECarromCameraMode::Placement);
            UE_LOG(LogTemp, Warning, TEXT("Switched to Placement camera in game mode"));
			PC->OnTurnStateChangedPC(NewState);
            Board->OnTurnStateChanged(ETurnStates::PlaceStriker);			


            break;
		case ETurnStates::Aim: 
            // Maybe enable UI for aiming
			PC->SetActiveCameraMode(ECarromCameraMode::Aim);
            PC->OnTurnStateChangedPC(NewState);
            Board->OnTurnStateChanged(ETurnStates::Aim);
            break;
        case ETurnStates::Flick:
            // Maybe enable UI for flicking
            PC->SetActiveCameraMode(ECarromCameraMode::Flick);
            PC->OnTurnStateChangedPC(NewState);
            Board->OnTurnStateChanged(ETurnStates::Flick);
            break;
        case ETurnStates::Resolve:
            // Maybe disable player input until physics is resolved
            if (Board)
            {
                Board->OnTurnStateChanged(ETurnStates::Resolve);
            }
            break;
			break;
	}


}


ACarromPlayerController* ACarromGameModeBase::GetActivePlayerController() const
{
	ACarromGameStateBase* GS = GetGameState<ACarromGameStateBase>();
    if (!GS) {
        UE_LOG(LogTemp, Error, TEXT("Failed to get GameState in GetActivePlayerController"));
        return nullptr;
    }

	int32 ActivePlayerIndex = GS->GetActivePlayerIndex();
    for(FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        ACarromPlayerController* PC = Cast<ACarromPlayerController>(*It);
        if (PC && PC->PlayerState && PC->PlayerState->GetPlayerId() == ActivePlayerIndex)
        {
            return PC;
        }
	}
    UE_LOG(LogTemp, Error, TEXT("GetActivePlayerController: No controller found for index %d"),ActivePlayerIndex);
	return nullptr;
}