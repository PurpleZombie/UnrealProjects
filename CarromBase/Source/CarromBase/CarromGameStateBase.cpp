// Fill out your copyright notice in the Description page of Project Settings.


#include "CarromGameStateBase.h"

ACarromGameStateBase::ACarromGameStateBase()
{
	
}

void ACarromGameStateBase::BeginPlay()
{
	UE_LOG(LogTemp, Warning, TEXT("CarromGameStateBase BeginPlay"));
	Super::BeginPlay();
	
}

APlayerState* ACarromGameStateBase::GetActivePlayerState() const
{
    if (PlayerArray.IsValidIndex(ActivePlayerIndex))
    {
        return PlayerArray[ActivePlayerIndex];
    }
    return nullptr;
}

void ACarromGameStateBase::SetActivePlayerIndex(int32 NewIndex)
{
    if (PlayerArray.IsValidIndex(NewIndex))
    {
        ActivePlayerIndex = NewIndex;
    }
}

int32 ACarromGameStateBase::GetActivePlayerIndex()
{
    return ActivePlayerIndex;
}

void ACarromGameStateBase::DecrementCoins(int32 Count)
{
    CoinsRemaining = FMath::Max(0, CoinsRemaining - Count);
}