// Fill out your copyright notice in the Description page of Project Settings.


#include "Pato.h"

#include "Block.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"

// Sets default values
APato::APato()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Setup the scene root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	//Setup the Pato's Mesh component
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh -> SetupAttachment(Root);

	//Setup the Pato's collider
	HitBox = CreateDefaultSubobject<UCapsuleComponent>(TEXT("HitBox"));
	HitBox -> SetupAttachment(Root);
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

FST_PatoStats APato::GetPatoStats() const
{
	return PatoTraits;
}

int32 APato::CalculateCompatibilityWithPato(const APato* OtherPato) const
{
	if (!IsValid(OtherPato) || OtherPato == this)
	{
		return 0;
	}
	return 0;
}

float APato::GetSimilarityScoreWithPato(const FST_PatoStats& OtherPatoStats) const
{
	return 0;
}

float APato::GetComplimentaryScoreWithPato(const FST_PatoStats& OtherPatoStats) const
{
	return 0;
}

// Called to bind functionality to input
/*
void APato::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}*/

