// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "CarromTurnState.h"
#include "CarromPlayerController.h"
#include "CarromBoard.h"

#include "CarromGameModeBase.generated.h"

class ACarromGameStateBase;
//class ACarromPlayerState;
//class UCarromTurnState;

UCLASS()
class CARROMBASE_API ACarromGameModeBase : public AGameMode
{
	GENERATED_BODY()
public:
    ACarromGameModeBase();
    ACarromBoard* Board;

    virtual void BeginPlay() override;

    // Who goes first, is the game over, advance the turn
    virtual void HandleMatchHasStarted() override;
    void AdvanceTurn();
    void CheckWinCondition();
    ACarromPlayerController* GetActivePlayerController() const;

    void OnPocketScored(APlayerController* ScoringPlayer);//, EPieceType Piece);
    // Called by PlayerController when striker is confirmed placed
    void OnStrikerPlaced();

    // Called by PlayerController when flick is confirmed
    void OnFlickConfirmed(FVector Direction, float Power);

    // Called by physics when all pieces have stopped moving
    void OnPhysicsResolved();

    // Direct access to the turn state machine
    UCarromTurnState* GetTurnState() const { return TurnState; }

private:
    UPROPERTY()
    UCarromTurnState* TurnState;    
    
    UFUNCTION()
    void OnTurnStateChanged(ETurnStates OldState, ETurnStates NewState);

    ACarromGameStateBase* GetCarromGameState() const;
	
};
