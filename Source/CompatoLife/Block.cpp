// Fill out your copyright notice in the Description page of Project Settings.

#include "Block.h"

#include "Pato.h"
#include "GridManager.h"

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

APato* ABlock::GetPato() const
{
	return Pato;
}

TArray<ABlock*> ABlock::GetNeighbours() const
{
	TArray<ABlock*> Neighbours;

	for (const TObjectPtr<ABlock>& Block : NeighbouringBlocks)
	{
		Neighbours.Add(Block);
	}

	return Neighbours;
}

void ABlock::InitializeBlock(int32 InBlockID, FIntPoint InGridPos, AGridManager* InGridManager)
{
	BlockID = InBlockID;
	GridPos = InGridPos;
	GridManager = InGridManager;
}

TArray<ABlock*> ABlock::FindNeighbours()
{
	NeighbouringBlocks.Empty();

	if (NeighbourOffsets.IsEmpty())
	{
		UE_LOG(LogTemp, Error, TEXT("No neighbour offsets set on the block!"));
		return TArray<ABlock*>{};
	}

	if (GridManager == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("No reference to GridManager on the block!"));
		return TArray<ABlock*>{};
	}

	for (int i = 0; i < NeighbourOffsets.Num(); ++i)
	{
		FIntPoint TempPosition = NeighbourOffsets[i] + GridPos;
		ABlock* Block = GridManager->GetBlockAtPos(TempPosition);
		if (Block != nullptr)
		{
			NeighbouringBlocks.Add(Block);
		}
	}

	if (IsValid(Pato))
	{
		Pato->FindNeighbours();
		return NeighbouringBlocks;
	}
	return NeighbouringBlocks;
}

void ABlock::AddPatoToBlock(APato* NewPato)
{
	if (!IsValid(NewPato))
	{
		UE_LOG(LogTemp, Error, TEXT("Adding Invalid Pato to Block!"));
		return;
	}
	Pato = NewPato;
	Pato->SetHomeBlock(this);
	Pato->FindNeighbours();

	for (ABlock* NeighbourBlock : GetNeighbours())
	{
		if (!IsValid(NeighbourBlock))
		{
			continue;
		}

		APato* NeighbourPato = NeighbourBlock->GetPato();

		if (IsValid(NeighbourPato))
		{
			NeighbourPato->FindNeighbours();
		}
	}
}

FVector ABlock::GetRandomPositionInBlock() const
{
	float RandX = FMath::FRandRange(RoomLowerBounds.X, RoomUpperBounds.X);
	float RandY = FMath::FRandRange(RoomLowerBounds.Y, RoomUpperBounds.Y);

	return FVector(RandX, RandY, FloorOffset);
}

FVector ABlock::GetExitPosition() const
{
	return ExitPos;
}