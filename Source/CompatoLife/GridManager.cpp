// Fill out your copyright notice in the Description page of Project Settings.


#include "GridManager.h"

#include "Block.h"
#include "PatoManager.h"
#include "Pato.h"
#include "PlayerPawn.h"

#include "CompatoSaveGame.h"
#include "MinigameSubsystem.h"
#include "LevelManager.h"

#include "ConfirmationWidget.h"

#include "EnhancedInputComponent.h"
#include "Math/Plane.h"
#include "Math/UnrealMathUtility.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Blueprint/WidgetLayoutLibrary.h"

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

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EIC->BindAction(IA_LeftClick, ETriggerEvent::Started, this, &AGridManager::OnLeftClickStarted);
		EIC->BindAction(IA_LeftClick, ETriggerEvent::Completed, this, &AGridManager::OnLeftClickCompleted);
	}

	ULevelManager * LM = GetGameInstance()->GetSubsystem<ULevelManager>();
	const bool Playing = IsValid(LM) && LM->IsGameplayStarted;
	UCompatoSaveGame* Save = Playing ? LM->GetCurrentSave() : nullptr;

	const bool GridReady = InitializeBuilding(Save);

	if (Playing && GridReady)
	{
		LM->RegisterGameplayActor(this);
	}
}

bool AGridManager::InitializeBuilding(UCompatoSaveGame* Save)
{
	if (!BlockClass)
		return false;

	if (!IsValid(Save) && MinMaxGridWidth.X <= 0)
		return false;

	if (IsValid(Save))
		RestoreSavedBlocks(Save);
	else
	{
		for (int32 X = 0; X < MinMaxGridWidth.X; ++X)
		{
			for (int32 Y = 0; Y < 4; ++Y)
			{
				AddBlockAtCell(FIntPoint(X, Y));
			}
		}

		for (const FIntPoint& Pos : StartBlocks)
		{
			if (ABlock* Block = GetBlockAtPos(Pos))
			{
				Block->SetIsOwned(true, 500);
			}
		}
	}

	for (const auto& Entry : Blocks)
	{
		if (IsValid(Entry.Value))
		{
			Entry.Value->FindNeighbours();
		}
	}

	const int32 Expected = IsValid(Save) ? Save->SavedBlocks.Num() : MinMaxGridWidth.X * 4;

	return Expected > 0 && Blocks.Num() == Expected;
}

// Called every frame
void AGridManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (IsDragging)
		RefreshDraggingBlockVisual();

}

// Helper to get where mouse is pointing on Grid
bool AGridManager::GetMousePlaneIntersection(const FVector& PlanePoint, FVector& OutIntersection)
{
	if (!IsValid(PC) || GetGameInstance()->GetSubsystem<UMinigameSubsystem>()->GetIsMinigameZoomedIn())
		return false;

	FVector RayOrigin;
	FVector RayDirection;

	float MouseX = 0.0f;
	float MouseY = 0.0f;

	if (!PC->GetMousePosition(MouseX, MouseY))
		return false;

	if (!PC->DeprojectScreenPositionToWorld(MouseX, MouseY, RayOrigin, RayDirection))
		return false;

	FVector PlaneNormal = FVector(0, 1, 0);//GetActorTransform().TransformVectorNoScale(FVector::YAxisVector).GetSafeNormal()

	float Denominator = FVector::DotProduct(RayDirection, PlaneNormal);

	if (FMath::IsNearlyZero(Denominator))
	{
		UE_LOG(LogTemp, Warning, TEXT("Ray is parallel to plane"));
		return false;
	}

	float Distance = FVector::DotProduct(PlanePoint - RayOrigin, PlaneNormal) / Denominator;

	if (Distance < 0.0f)
	{
		UE_LOG(LogTemp, Warning, TEXT("Intersection is behind camera"));
		return false;
	}

	FPlane GridPlane(PlanePoint, PlaneNormal);

	OutIntersection = FMath::RayPlaneIntersection(RayOrigin, RayDirection, GridPlane);

	OutIntersection -= GetActorUpVector() * 99.9f;

	return true;
}

FVector AGridManager::GetInteractionPlane() const
{
	FVector PlaneNormal = GetActorTransform().TransformVectorNoScale(FVector::YAxisVector).GetSafeNormal();
	return GetActorLocation() - PlaneNormal * PlaneOffset;
}

void AGridManager::OnLeftClickStarted()
{
	if (!IsValid(PC))
		return;

	APlayerPawn* PlayerPawn = Cast<APlayerPawn>(PC->GetPawn());
	if (IsValid(PlayerPawn))
	{
		if (PlayerPawn->GetIsPatoSelected())
			return;

		if (!IsBuildMode)
		{
			AActor* HitActor = PlayerPawn->LineTraceActor();
			ABlock* HitBlock = PlayerPawn->GetBlockFromActor(HitActor);

			//A Pato in the queue can overlap a buyable block
			if (Cast<APato>(HitActor) || (IsValid(HitBlock) && HitBlock->GetIsOwned()))
				return;
		}
	}

	FVector Intersection;

	if (!GetMousePlaneIntersection(GetInteractionPlane(), Intersection))
		return;

	FIntPoint GridPos = WorldToGrid(Intersection);

	SelectedBlock = GetBlockAtPos(GridPos);

	if (!IsValid(SelectedBlock))
	{
		SelectedBlock = nullptr;
		IsDragging = false;
		return;
	}

	if (!SelectedBlock->GetIsOwned() && !IsValid(ConfirmationWidget) && !PlayerPawn->GetIsBlockSelected())
	{
		if (AttemptBuyBlock(SelectedBlock))
			return;
	}

	if (IsBuildMode)
	{
		OriginalLocation = SelectedBlock->GetActorLocation();
		DragOffset = OriginalLocation - Intersection;
		DragOffset.Y -= 200.0f;
		IsDragging = true;
	}
	else
	{
		SelectedBlock = nullptr;
		IsDragging = false;
	}
}

void AGridManager::OnLeftClickCompleted()
{
	if (!IsBuildMode || !IsValid(SelectedBlock))
	{
		SelectedBlock = nullptr;
		IsDragging = false;
		OriginalLocation = FVector::ZeroVector;
		DragOffset = FVector::ZeroVector;
		return;
	}

	ABlock* DraggedBlock = SelectedBlock;

	FVector Intersection;

	if (!GetMousePlaneIntersection(GetInteractionPlane(), Intersection))
	{
		UpdateBlockLocation(DraggedBlock);
		SelectedBlock = nullptr;
		IsDragging = false;
		OriginalLocation = FVector::ZeroVector;
		DragOffset = FVector::ZeroVector;
		return;
	}

	FIntPoint TargetPos = WorldToGrid(Intersection);

	ABlock* TargetBlock = GetBlockAtPos(TargetPos);

	if (IsValid(TargetBlock))
	{
		SwapBlocks(DraggedBlock, TargetBlock);
	}
	else if (SwapBlockEmpty(DraggedBlock, TargetPos))
	{
		UpdateBlockLocation(DraggedBlock);
	}

	if (IsValid(DraggedBlock))
		UpdateBlockLocation(DraggedBlock);

	SelectedBlock = nullptr;
	IsDragging = false;
	OriginalLocation = FVector::ZeroVector;
	DragOffset = FVector::ZeroVector;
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

bool AGridManager::IsGridSpaceOccupied(FIntPoint Coordinates) const
{
	return IsValid(GetBlockAtPos(Coordinates));
}

ABlock* AGridManager::GetBlockAtPos(FIntPoint Coordinates) const
{
	ABlock* const* FoundBlock = Blocks.Find(Coordinates);

	if (FoundBlock && IsValid(*FoundBlock))
		return *FoundBlock;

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

	if (Coordinates.Y == 0)
		return true;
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

	if (!SpawnedBlock)
		return;

	if (SpawnedBlock)
	{
		SpawnedBlock->InitializeBlock(NextBlockID, Coordinates, this);
		++NextBlockID;
	}
	
	Blocks.Add(FIntPoint(Coordinates), SpawnedBlock);

	if (Materials.Num() > 0 && IsValid(SpawnedBlock->GetBlockMesh()) && SpawnedBlock->GetIsOwned())
		SetRandomColor(SpawnedBlock);
}

void AGridManager::SetRandomColor(ABlock* Block)
{
	int32 RandomColorIndex = FMath::RandRange(0, Materials.Num() - 1);
	Block->GetBlockMesh()->SetMaterial(2, Materials[RandomColorIndex]);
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

	// Update blocks
	Blocks.Add(PosA, B);
	Blocks.Add(PosB, A);
	B->SetGridPos(PosA);
	A->SetGridPos(PosB);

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

bool AGridManager::SwapBlockEmpty(ABlock* A, FIntPoint Destination)
{
	if (!IsValid(A))
		return false;

	FIntPoint OldPos = A->GetGridPos();

	if (OldPos == Destination)
		return false;

	Blocks.Remove(OldPos);

	//Removing from original shouldnt break placement rules
	TArray<ABlock*> AffectedBlocks;
	
	for (ABlock* Neighbour : A->FindNeighbours())
	{
		TSet<ABlock*> VisitedBlocks;
		if (!CheckHasReachedGround(Neighbour, A, VisitedBlocks))
		{
			Blocks.Add(OldPos, A);
			return false;
		}
	}

	// The destination must be placeable
	if (!IsBlockPlaceable(Destination))
	{
		Blocks.Add(OldPos, A);
		return false;
	}

	// Collect the block and its neighbours
	AffectedBlocks.Empty();
	AffectedBlocks.AddUnique(A);

	for (ABlock* Neighbour : A->FindNeighbours())
	{
		if (IsValid(Neighbour))
			AffectedBlocks.AddUnique(Neighbour);
	}

	// Update the block's grid position and cell data
	Blocks.Add(Destination, A);
	A->SetGridPos(Destination);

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
	return true;
}

bool AGridManager::CheckHasReachedGround(ABlock* CurrentBlock, ABlock* RemovedBlock, TSet<ABlock*>& VisitedBlocks)
{
	if (!IsValid(CurrentBlock))
		return false;

	if (CurrentBlock == RemovedBlock)
		return false;
	
	if (VisitedBlocks.Contains(CurrentBlock))
		return false;

	//Check if block is at 0
	if (CurrentBlock->GetGridPos().Y == 0)
		return true;

	//Add to Visited to avoid revisting same blocks through other checks
	VisitedBlocks.Add(CurrentBlock);

	for (ABlock* Neighbour : CurrentBlock->FindNeighbours())
	{
		if (CheckHasReachedGround(Neighbour, RemovedBlock, VisitedBlocks))//Does Check for each neighbour that sprawls into its own checks untill it reaches the ground if, it cant it will return false
			return true;
	}

	return false;
}

void AGridManager::UpdateBlockLocation(ABlock* Block)
{
	if (!IsValid(Block))
		return;

	FVector WorldPos = GridToWorld(Block->GetGridPos());

	Block->SetActorLocation(WorldPos);
}

void AGridManager::RefreshDraggingBlockVisual()
{
	if (!IsDragging || !IsValid(SelectedBlock))
		return;

	FVector Intersection;

	if (!GetMousePlaneIntersection(GetInteractionPlane(), Intersection))
		return;

	SelectedBlock->SetActorLocation(Intersection + DragOffset);
}

bool AGridManager::AttemptBuyBlock(ABlock* Block)
{
	ULevelManager* LM = GetGameInstance()->GetSubsystem<ULevelManager>();
	
	if (!Block->GetBlockStatusActive())
		return false;

	ConfirmationWidget = CreateWidget<UConfirmationWidget>(PC, ConfirmationWidgetClass);
	
	if (!IsValid(ConfirmationWidget))
		return false;
	
	ConfirmationWidget->SpawnConfirmationWidget(BlockCost, Block, this);
	ConfirmationWidget->AddToViewport();
	
	return true;
}

void AGridManager::SetBlockCost(int32 NewCost)
{
	BlockCost = NewCost;
}

void AGridManager::RemoveConfirmationWidget()
{
	if (ConfirmationWidget)
	{
		ConfirmationWidget->RemoveFromParent();
		ConfirmationWidget = nullptr;
	}
}

void AGridManager::UpdateBuyableBlocks(ABlock* Block)
{
	for (ABlock* Neighbour : Block->FindNeighbours())
	{
		if (!Neighbour->GetIsOwned() && !Neighbour->GetBlockStatusActive())
		{
			Neighbour->UpdateBlockStatusMesh(EBlockStatus::Buy);
			Neighbour->ToggleBlockStatus();
		}
	}
}

ABlock* AGridManager::GetBlockAtID(int32 ID)
{
	for (const TPair<FIntPoint, ABlock*>& Pair : Blocks)
	{
		if (IsValid(Pair.Value) && Pair.Value->GetBlockID() == ID)
			return Pair.Value;
	}

	return nullptr;
}

void AGridManager::GridSaveData(UCompatoSaveGame* Save)
{
	if (!IsValid(Save))
		return;

	Save->SavedBlocks.Empty();
	Save->BlockCost = BlockCost;

	for (const TPair<FIntPoint, ABlock*>& Pair : Blocks)
	{
		ABlock* Block = Pair.Value;

		if (!IsValid(Block))
			continue;

		FSavedBlock SavedBlock;

		SavedBlock.BlockID = Block->GetBlockID();
		SavedBlock.GridPos = Block->GetGridPos();
		SavedBlock.IsOwned = Block->GetIsOwned();
		SavedBlock.CurrentBlockStatus = Block->GetCurrentBlockStatus();
		SavedBlock.BlockStatusActive = Block->GetBlockStatusActive();
		SavedBlock.ActiveMinigame = Block->GetActiveMinigame();
		SavedBlock.TimeTillMinigame = Block->GetTimeTillMinigame();
		SavedBlock.RentTimer = Block->GetRentTimer();

		Block->SaveFurnitureData(SavedBlock);
		Save->SavedBlocks.Add(SavedBlock);
	}
}

void AGridManager::RestoreSavedBlocks(UCompatoSaveGame* Save)
{
	if (!IsValid(Save))
		return;

	const bool HasGeneratorOutage = Save->SaveVersion >= 2 && Save->SavedGenerator.IsActive;
	int32 HighestBlockID = INDEX_NONE;

	for (const FSavedBlock& SavedBlock : Save->SavedBlocks)
	{
		AddBlockAtCell(SavedBlock.GridPos);
		ABlock* Block = GetBlockAtPos(SavedBlock.GridPos);
		if (!IsValid(Block))
		{
			UE_LOG(LogTemp, Error, TEXT("Could not spawn saved block %d"), SavedBlock.BlockID);
			continue;
		}

		Block->RestoreSavedData(SavedBlock, Save->SaveVersion, HasGeneratorOutage);
		HighestBlockID = FMath::Max(HighestBlockID, SavedBlock.BlockID);
	}

	NextBlockID = HighestBlockID + 1;
	if (Save->SaveVersion >= 2)
		BlockCost = Save->BlockCost;
}