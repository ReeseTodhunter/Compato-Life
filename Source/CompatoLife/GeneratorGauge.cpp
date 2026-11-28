// Fill out your copyright notice in the Description page of Project Settings.


#include "GeneratorGauge.h"

// Sets default values
AGeneratorGauge::AGeneratorGauge()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Setup the scene root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	//Setup the Genrator's Mesh component
	GeneratorGaugeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GeneratorGaugeMesh"));
	GeneratorGaugeMesh->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void AGeneratorGauge::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AGeneratorGauge::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

