// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "CarromTurnState.h"


#include "CarromGameStateBase.generated.h"

/**
 * 
 */
UCLASS()
class CARROMBASE_API ACarromGameStateBase : public AGameState
{
	GENERATED_BODY()
public:
	// Sets default values for this component's properties
	ACarromGameStateBase();

	// Called when the game starts
	virtual void BeginPlay() override;

    UPROPERTY(BlueprintReadOnly, Category = "Match")
    int32 ActivePlayerIndex = 0;

    // Total coins remaining on the board
    UPROPERTY(BlueprintReadOnly, Category = "Match")
    int32 CoinsRemaining = 19; // 9 white + 9 black + 1 queen

    // Whether the queen has been pocketed this match
    UPROPERTY(BlueprintReadOnly, Category = "Match")
    bool bQueenPocketed = false;

    // Current turn phase — read by PlayerController to gate input
    UPROPERTY(BlueprintReadOnly, Category = "Match")
    ETurnStates CurrentTurnState = ETurnStates::BoardOverview;

    // Convenience helpers
    APlayerState* GetActivePlayerState() const;
    void SetActivePlayerIndex(int32 NewIndex);
	int32 GetActivePlayerIndex();
    void DecrementCoins(int32 Count = 1);
};
