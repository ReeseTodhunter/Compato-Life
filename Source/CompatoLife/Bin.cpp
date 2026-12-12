// Fill out your copyright notice in the Description page of Project Settings.


#include "Bin.h"

#include "Pato.h"

#include "Components/BoxComponent.h"

// Sets default values
ABin::ABin()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Setup the scene root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	//Setup the Bin's Mesh component
	BinMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BinMesh"));
	BinMesh->SetupAttachment(Root);

	//Setup the Bins's collider
	HitBox = CreateDefaultSubobject<UBoxComponent>(TEXT("HitBox"));
	HitBox->SetupAttachment(Root);
	HitBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	HitBox->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

// Called when the game starts or when spawned
void ABin::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABin::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABin::SetPato(APato* NewPato)
{
	if (!IsValid(NewPato))
	{
		return;
	}

	Pato = NewPato;
}

APato* ABin::GetPato() const
{
	return Pato;
}

void ABin::SetEvicted(bool IsEvicted)
{
	Evicted = IsEvicted;
}

bool ABin::GetEvicted() const
{
	return Evicted;
}

FTransform ABin::GetPatoTransform() const
{
	return PatoTransform;
}

UAnimSequence* ABin::GetPatoAnimation() const
{
	return PatoAnimation;
}

float ABin::GetTimer() const
{
	return Timer;
}

AOutsideWaypoint* ABin::GetConnectedWaypoint() const
{
	return ConnectedWaypoint;
}