

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VSClass1.generated.h"

UCLASS()
class UDEMY1TEST_API AVSClass1 : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AVSClass1();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	
	
};
