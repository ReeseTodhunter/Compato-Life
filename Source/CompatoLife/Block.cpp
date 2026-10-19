// Fill out your copyright notice in the Description page of Project Settings.


#include "Block.h"

// Sets default values
ABlock::ABlock()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Setup the scene root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	//Setup the Pato's Mesh component
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);

	//Setup the Door Position Scene node
	DoorPosition = CreateDefaultSubobject<USceneComponent>(TEXT("DoorPosition"));
	DoorPosition->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void ABlock::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABlock::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABlock::InitializeBlock(int32 InBlockID, FIntPoint InGridPos, AGridManager* InGridManager)
{
	BlockID = InBlockID;
	GridPos = InGridPos;
}

TArray<ABlock*> ABlock::FindNeighbours() const
{
	TArray<ABlock*> blocks;
	return blocks;
}