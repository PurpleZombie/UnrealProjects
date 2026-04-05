// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "TurnConfig.h"
#include "CarromPlayerController.generated.h"


class UInputMappingContext;
class UInputAction;
class ACameraPawn;

/**
 * 
 */
UCLASS()
class CARROMBASE_API ACarromPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	//ACarromPlayerController();
	void SetActiveCameraMode(ECarromCameraMode NewMode, float ManualBlendTime = 1.f);
	void OnTurnStateChangedPC(ETurnStates NewState);
protected:	
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	

	
	void OnToggleCamera(const FInputActionValue& Value);
	ACameraPawn* GetCarromPawn() const;

	
	void Tick(float DeltaTime);	
	//virtual void OnPossess(APawn* InPawn) override;

	void PanCamera(const FInputActionValue& Value);
	
	//void OnTurnCamera(const FInputActionValue& Value);
	//void OnZoomCamera(const FInputActionValue& Value);


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	UInputMappingContext* CarromMapContextOverview;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	UInputMappingContext* CarromMapContextPlacement;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	UInputMappingContext* CarromMapContextAim;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	UInputMappingContext* CarromMapContextFlick;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	UInputAction* CameraSwitchAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	UInputAction* CameraPanAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	UInputAction* StrikerFlickAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	UInputAction* TransitionForwardAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	UInputAction* TransitionBackwardAction;

private:
	FVector OnMoveStriker(const FInputActionValue& Value);
	void OnConfirmPlacement(const FInputActionValue& Value);

	void SetInputContext(UInputMappingContext* NewContext, int32 Priority = 0);
	



	bool bStrikerPlacementActive = false;
	


};
