// Fill out your copyright notice in the Description page of Project Settings.


#include "GridManager.h"

// Sets default values
AGridManager::AGridManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AGridManager::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AGridManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

FIntPoint AGridManager::WorldToGrid(FVector WorldPos)
{
	float X = WorldPos.X;
	float Y = WorldPos.Z;

	int32 GridX = FMath::FloorToInt(X / (CellSize * 1.17)); // * by 1.17 to account for object dimensions
	int32 GridY = FMath::FloorToInt(Y / CellSize);

	return FIntPoint(GridX, GridY);
}

FVector AGridManager::GridToWorld(FIntPoint GridPos)
{
	float WorldX = (GridPos.X * 1.17 * CellSize);
	float WorldY = (GridPos.Y * CellSize);

	FVector BlocKPos = FVector(WorldX, 0, WorldY);
	FVector WorldPos = GetActorTransform().TransformPosition(BlocKPos);

	return WorldPos;
}

int32 AGridManager::FindCellIndex(FIntPoint Coordinates) const
{
	for (int32 i = 0; i < GridCells.Num(); ++i)
	{
		if (GridCells[i].Coordinates == Coordinates)
			return i;
	}

	return -1;
}

AActor* AGridManager::GetBlockAtPos(FIntPoint Coordinates) const
{
	int32 blockindex = FindCellIndex(Coordinates);
	
	if (blockindex != -1)
		return GridCells[blockindex].Block;
	else
		return nullptr;
}

bool AGridManager::IsBlockPlaceable(FIntPoint Coordinates) const
{
	// Checks whether the grid coordinates are outside the valid bounds
	// Blocks cannot be placed below Y = 0 and the horizontal bounds are calculated
	// from the difference between the maximum and minimum grid widths these split
	// evenly across both sides of the initial grid width. The right extension
	// starts at X = MinGridWidth - 1 while the left extension starts at X = 0
	if ((Coordinates.Y < 0) || (Coordinates.X > (((MinMaxGridWidth.Y - MinMaxGridWidth.X) / 2) + (MinMaxGridWidth.X - 1))) || (Coordinates.X < (0 - ((MinMaxGridWidth.Y - MinMaxGridWidth.X) / 2))))
		return false;

	if (FindCellIndex(Coordinates) != -1)
		return false;

	if ((FindCellIndex(FIntPoint(Coordinates.X - 1, Coordinates.Y)) != -1) || (FindCellIndex(FIntPoint(Coordinates.X + 1, Coordinates.Y)) != -1))
		return true;
	else if (FindCellIndex(FIntPoint(Coordinates.X, Coordinates.Y - 1)) != -1)
		return true;
	else
		return false;
}

void AGridManager::AddBlockAtCell(FIntPoint Coordinates)
{
	if (FindCellIndex(Coordinates) != -1)
		return;

	FVector WorldPos = GridToWorld(Coordinates);

}