// Fill out your copyright notice in the Description page of Project Settings.


#include "TrashMinigame.h"

// Sets default values for this component's properties
UTrashMinigame::UTrashMinigame()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UTrashMinigame::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UTrashMinigame::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

