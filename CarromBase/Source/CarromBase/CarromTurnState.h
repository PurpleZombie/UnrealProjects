// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TurnConfig.h"
#include "Components/ActorComponent.h"
#include "CarromTurnState.generated.h"



DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
	FOnTurnStateChanged,
	ETurnStates, OldState,
	ETurnStates, NewState);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class CARROMBASE_API UCarromTurnState : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UCarromTurnState();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;	

	void EnterState(ETurnStates NewState);
	ETurnStates GetCurrentState() const { return CurrentState; }
	
	UPROPERTY(BlueprintAssignable, Category = "Turn")
	FOnTurnStateChanged OnTurnStateChanged;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	

private:	
	ETurnStates CurrentState;
	// How long to show the board overview before auto-switching
	UPROPERTY(EditDefaultsOnly, Category = "Turn Settings")
	float OverviewDuration = 5.f;

	FTimerHandle AutoSwitchHandle;
	// Called every frame
	

		
};
