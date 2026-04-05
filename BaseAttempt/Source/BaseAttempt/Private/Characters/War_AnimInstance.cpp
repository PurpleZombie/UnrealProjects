// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "Characters/War_AnimInstance.h"
#include "Characters/Warrior.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"




void UWar_AnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	WarriorCharacter = Cast<AWarrior>(TryGetPawnOwner());
	
	if (WarriorCharacter)
	{
		WarriorMovementComponent = WarriorCharacter->GetCharacterMovement();
		//WarriorCharacter->Jumped.AddDynamic(this, &UWar_AnimInstance::OnJumped);
	}


}

void UWar_AnimInstance::NativeUpdateAnimation(float DeltaTime)
{
	Super::NativeUpdateAnimation(DeltaTime);
	if (WarriorMovementComponent)
	{
		GroundSpeed = WarriorMovementComponent->Velocity.Size2D();
		bIsInAir = WarriorMovementComponent->IsFalling();
		bIsInAirUp = WarriorMovementComponent->IsFlying();
	}

}
