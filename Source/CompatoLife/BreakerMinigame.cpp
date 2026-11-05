// Fill out your copyright notice in the Description page of Project Settings.


#include "BreakerMinigame.h"

// Sets default values for this component's properties
UBreakerMinigame::UBreakerMinigame()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UBreakerMinigame::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UBreakerMinigame::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UBreakerMinigame::InitializeBreaker(UStaticMeshComponent* BoardMesh, const TArray<UStaticMeshComponent*>& SwitchMeshes)
{
	BreakerBoardMesh = BoardMesh;
	BreakerSwitchMesh.Empty();

	for (UStaticMeshComponent* Switch : SwitchMeshes)
		BreakerSwitchMesh.Add(Switch);
}

