// Fill out your copyright notice in the Description page of Project Settings.


#include "GridManager.h"
#include "EnhancedInputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Block.h"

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

	PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	for (int32 i = 0; i < MinMaxGridWidth.X; ++i)
	{
		for (int32 j = 0; j < 3; ++j)
		{
			AddBlockAtCell(FIntPoint(i, j));
		}
	}

	if (UEnhancedInputComponent* EIC =
		Cast<UEnhancedInputComponent>(InputComponent))
	{
		EIC->BindAction(IA_LeftClick, ETriggerEvent::Started,this, &AGridManager::OnLeftClickStarted);
		EIC->BindAction(IA_LeftClick, ETriggerEvent::Completed, this, &AGridManager::OnLeftClickCompleted);
	}	
}

// Called every frame
void AGridManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (IsDragging)
		RefreshDraggingBlockVisual();

}

void AGridManager::OnLeftClickStarted()
{
	FHitResult Hit;

	if (PC && PC->GetHitResultUnderCursorByChannel(UEngineTypes::ConvertToTraceType(ECC_Visibility), true, Hit))
		SelectedBlock = Cast<ABlock>(Hit.GetActor());

	if (IsValid(SelectedBlock) && isBuildMode)
	{
		OriginalLocation = SelectedBlock->GetActorLocation();
		IsDragging = true;
	}
}

void AGridManager::OnLeftClickCompleted()
{
	if (!isBuildMode)
		return;
	
	FHitResult Hit;
	ABlock* TargetBlock = nullptr;

	if(PC->GetHitResultUnderCursorByChannel(UEngineTypes::ConvertToTraceType(ECC_Visibility), true, Hit))
		TargetBlock = Cast<ABlock>(Hit.GetActor());

	UE_LOG(LogTemp, Warning, TEXT("TargetBlock: %s"), *TargetBlock->GetName());
	UE_LOG(LogTemp, Warning, TEXT("SelectedBlock: %s"), *SelectedBlock->GetName());

	if (IsValid(TargetBlock) && IsValid(SelectedBlock))
	{
		SwapBlocks(SelectedBlock, GetBlockAtPos(WorldToGrid(Hit.Location)));
	}
	else
		SwapBlockEmpty(SelectedBlock, WorldToGrid(Hit.Location));

	IsDragging = false;

	//if (IsValid(SelectedBlock))
	//{
	//	SelectedBlock->SetActorLocation(OriginalLocation);
	//	SelectedBlock = nullptr;
	//}

	OriginalLocation = FVector::ZeroVector;
}

FIntPoint AGridManager::WorldToGrid(FVector WorldPos)
{
	FVector LocalPos = GetActorTransform().InverseTransformPosition(WorldPos);

	float X = LocalPos.X;
	float Y = LocalPos.Z;

	int32 GridX = FMath::RoundToInt32(X / (CellSize * 1.17)); // * by 1.17 to account for object dimensions
	int32 GridY = FMath::RoundToInt32(Y / CellSize);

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


bool AGridManager::IsGridSpaceOccupied(FIntPoint Coordinates) const
{
	if (FindCellIndex(Coordinates) != -1)
		return true;
	else
		return false;
}

ABlock* AGridManager::GetBlockAtPos(FIntPoint Coordinates) const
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

	if (IsGridSpaceOccupied(Coordinates))
		return false;

	if ((IsGridSpaceOccupied(FIntPoint(Coordinates.X - 1, Coordinates.Y))) || (IsGridSpaceOccupied(FIntPoint(Coordinates.X + 1, Coordinates.Y))))
		return true;
	else if (IsGridSpaceOccupied(FIntPoint(Coordinates.X, Coordinates.Y - 1)) || IsGridSpaceOccupied(FIntPoint(Coordinates.X, Coordinates.Y + 1)))
		return true;
	else
		return false;
}

void AGridManager::AddBlockAtCell(FIntPoint Coordinates)
{
	if (IsGridSpaceOccupied(Coordinates))
		return;

	FVector WorldPos = GridToWorld(Coordinates);
	FTransform SpawnTransform(FRotator::ZeroRotator, WorldPos, FVector(1.0f, 1.0f, 1.0f));
	ABlock* SpawnedBlock = GetWorld()->SpawnActor<ABlock>(BlockClass, SpawnTransform);

	if (SpawnedBlock)
	{
		SpawnedBlock->InitializeBlock(NextBlockID, Coordinates, this);
		++NextBlockID;
	}
	FST_GridCell NewCell;
	NewCell.Coordinates = Coordinates;
	NewCell.Block = SpawnedBlock;

	int32 randomColorIndex = FMath::RandRange(0, Materials.Num() - 1);

	SpawnedBlock->GetBlockMesh()->SetMaterial(2, Materials[randomColorIndex]);

	GridCells.Add(NewCell);
}

void AGridManager::SwapBlocks(ABlock* A, ABlock* B)
{
	if (!IsValid(A) || !IsValid(B) || A == B)
		return;

	TArray<ABlock*> AffectedBlocks;

	// Collect A and its neighbours before swapping
	AffectedBlocks.AddUnique(A);
	AffectedBlocks.AddUnique(B);

	for (ABlock* Neighbour : A->FindNeighbours())
	{
		if (IsValid(Neighbour))
			AffectedBlocks.AddUnique(Neighbour);
	}

	FIntPoint PosA = A->GetGridPos();
	FIntPoint PosB = B->GetGridPos();

	int32 IndexA = FindCellIndex(PosA);
	int32 IndexB = FindCellIndex(PosB);

	if (IndexA == -1 || IndexB == -1)
		return;

	// Swap grid positions
	A->SetGridPos(PosB);
	B->SetGridPos(PosA);

	// Update cell data
	GridCells[IndexA].Block = B;
	GridCells[IndexA].Coordinates = PosB;
	GridCells[IndexB].Block = A;
	GridCells[IndexB].Coordinates = PosA;

	UpdateBlockLocation(A);
	UpdateBlockLocation(B);

	// Collect A and its neighbours after swapping
	for (ABlock* Neighbour : A->FindNeighbours())
	{
		if (IsValid(Neighbour))
			AffectedBlocks.AddUnique(Neighbour);
	}

	// Refresh neighbours for every affected block
	for (ABlock* Block : AffectedBlocks)
	{
		if (IsValid(Block))
			Block->FindNeighbours();
	}

	SelectedBlock = nullptr;
}

void AGridManager::SwapBlockEmpty(ABlock* A, FIntPoint Destination)
{
	if (!IsValid(A))
		return;

	FIntPoint OldPos = A->GetGridPos();

	if (OldPos == Destination)
		return;

	// The destination must be placeable
	if (!IsBlockPlaceable(Destination))
		return;

	// Find the block's existing grid cell
	int32 Index = FindCellIndex(OldPos);

	if (Index == -1)
		return;

	// Collect the block and its neighbours
	TArray<ABlock*> AffectedBlocks;
	AffectedBlocks.AddUnique(A);

	for (ABlock* Neighbour : A->FindNeighbours())
	{
		if (IsValid(Neighbour))
			AffectedBlocks.AddUnique(Neighbour);
	}

	// Update the block's grid position and cell data
	A->SetGridPos(Destination);

	GridCells[Index].Coordinates = Destination;
	GridCells[Index].Block = A;

	UpdateBlockLocation(A);

	// Collect the block and its neighbours
	for (ABlock* Neighbour : A->FindNeighbours())
	{
		if (IsValid(Neighbour))
			AffectedBlocks.AddUnique(Neighbour);
	}

	// Refresh neighbour data for every affected block
	for (ABlock* Block : AffectedBlocks)
	{
		if (IsValid(Block))
			Block->FindNeighbours();
	}

	SelectedBlock = nullptr;
}

void AGridManager::UpdateBlockLocation(ABlock* Block)
{
	if (!IsValid(Block))
		return;

	FVector WorldPos = GridToWorld(Block->GetGridPos());

	Block->SetActorLocation(WorldPos);
}

void AGridManager::RefreshDraggingBlockVisual() // remove clipping on initital move thru 
{
	if (!(IsValid(SelectedBlock)))
		return;

	FHitResult Hit;
	FVector NewLocation;

	if (PC->GetHitResultUnderCursorByChannel(UEngineTypes::ConvertToTraceType(ECC_Visibility), true, Hit))
	{
		FVector TargetLocation = Hit.Location;
		TargetLocation.Y = OriginalLocation.Y - 200;
		
		NewLocation = FMath::VInterpTo(SelectedBlock->GetActorLocation(), TargetLocation, GetWorld()->GetDeltaSeconds(), 10.0f);
	}
	SelectedBlock->SetActorLocation(NewLocation);
}