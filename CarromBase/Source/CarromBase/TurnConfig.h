#pragma once

#include "CoreMinimal.h"
#include "TurnConfig.generated.h"


UENUM(BlueprintType)
enum class ECarromCameraMode :uint8 {    
    Overview      UMETA(DisplayName = "Overview"),
    Placement     UMETA(DisplayName = "Placement"),
    Aim           UMETA(DisplayName = "Aim"),
	Flick         UMETA(DisplayName = "Aim"),
    ShotFollow    UMETA(DisplayName = "Shot Follow")

};


UENUM(BlueprintType)
enum class ETurnStates : uint8
{
	GameStart,
	BoardOverview,
	PlaceStriker,
	Aim,
	Flick,
	Resolve        // Check pockets, update score, next turn
};

UENUM()
enum class EGameAction : uint8
{
	PlaceStriker,
	Aim,
	Flick
};
