// Fill out your copyright notice in the Description page of Project Settings.


#include "Pato.h"

// Sets default values
APato::APato()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void APato::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void APato::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void APato::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

