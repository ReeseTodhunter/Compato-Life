// Fill out your copyright notice in the Description page of Project Settings.

#include "Block.h"

#include "PlayerPawn.h"
#include "Inventory.h"
#include "Pato.h"
#include "GridManager.h"
#include "WaypointComponent.h"
#include "BreakerMinigame.h"
#include "TrashMinigame.h"
#include "BackButtonWidget.h"
#include "GeneratorMinigame.h"
#include "FurnitureData.h"
#include "Furniture.h"
#include "Rent.h"
#include "ItemTypes.h"

#include "CompatoSaveGame.h"
#include "LevelManager.h"
#include "MinigameSubsystem.h"

#include "Components/SpotLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "NiagaraComponent.h"

// Sets default values
ABlock::ABlock()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Setup the scene root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	//Setup the Block's Mesh component
	BlockMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BlockMesh"));
	BlockMesh->SetupAttachment(Root);

	//Setup the BlockStatusMesh component
	BlockStatusMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BlockStatusMesh"));
	BlockStatusMesh->SetupAttachment(Root);

	// Setup Breaker Minigame Meshes
	BreakerBoardMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BreakerBoard"));
	BreakerBoardMesh->SetupAttachment(Root);

	// Setup Trash Minigame Component
	TrashC = CreateDefaultSubobject<UTrashMinigame>(TEXT("TrashMinigame"));

	// Setup Breaker Minigame Component
	Breaker = CreateDefaultSubobject<UBreakerMinigame>(TEXT("BreakerMinigame"));

	// Setup Rent Component
	RentComponent = CreateDefaultSubobject<URent>(TEXT("Rent"));

	for (int32 i = 0; i < 4; i++)
	{
		UStaticMeshComponent* Switch = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("BreakerSwitch_%d"), i));
		Switch->SetupAttachment(BreakerBoardMesh);
		BreakerSwitchMesh.Add(Switch);
	}

	Light = CreateDefaultSubobject<USpotLightComponent>(TEXT("Light"));
	Light->SetupAttachment(Root);

	LightBlocker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LightBlocker"));
	LightBlocker->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void ABlock::BeginPlay()
{
	Super::BeginPlay();

	GetComponents<UWaypointComponent>(Waypoints);

	InitializeMinigames();

	TimeTillMinigame = FMath::RandRange(MinigameTimerRange.X, MinigameTimerRange.Y);

	PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	MG = GetGameInstance()->GetSubsystem<UMinigameSubsystem>();
	LM = GetGameInstance()->GetSubsystem<ULevelManager>();

	LM->AddCash(10.0f);

	UpdateBlockStatusMesh(EBlockStatus::None);

	if (!IsValid(FurnitureClass.Get()) || Boxes.IsEmpty())
	{
		return;
	}

	Furniture.Empty();

	AFurniture* Drawer = nullptr;
	AFurniture* TV = nullptr;

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	for (int32 i = 0; i < Boxes.Num(); ++i)
	{
		UFurnitureData* Data = Boxes[i];
		if (!IsValid(Data))
		{
			UE_LOG(LogTemp, Warning, TEXT("%s: Boxes[%d] is empty."), *GetName(), i);
			continue;
		}

		AFurniture* TempFurniture = GetWorld()->SpawnActor<AFurniture>(FurnitureClass, GetActorTransform(), SpawnParams);

		if (!IsValid(TempFurniture))
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to spawn furniture"));
			continue;
		}

		switch(Boxes[i]->GetFurnitureType())
		{
			case EFurnitureType::TV:
			{
				TV = TempFurniture;
				break;
			}
			case EFurnitureType::TVSet:
			{
				Drawer = TempFurniture;
				break;
			}
		}
		TempFurniture->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform);
		TempFurniture->SetFurniture(Boxes[i]);
		Furniture.AddUnique(TempFurniture);
	}

	if (IsValid(TV) && IsValid(Drawer))
	{
		UE_LOG(LogTemp, Error, TEXT("Attaching TV to Drawer"));
		TV->AttachToActor(Drawer, FAttachmentTransformRules::KeepWorldTransform);
		Drawer->AddToConnectedFurniture(TV);
	}

	SetLightOn(false);

	BlockStatusBaseLocation = BlockStatusMesh->GetRelativeLocation();
	
	if (!WallpaperMaterials.IsEmpty())
	{
		BlockMaterial = WallpaperMaterials[FMath::RandRange(0, WallpaperMaterials.Num() - 1)];
		BlockMesh->SetMaterial(1, BlockMaterial);
	}
	else
	{
		BlockMaterial = BlockMesh->GetMaterial(1);
	}
}

// Called every frame
void ABlock::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IsValid(MG))
		return;

	bool ApartmentMinigameActive = MG->GetIsAptMinigameActive();
	bool BlockHasApartmentMinigame = (ActiveMinigame == EMinigameType::AptGenerator || ActiveMinigame == EMinigameType::AptDumpster);

	if (!ApartmentMinigameActive && BlockHasApartmentMinigame)
	{
		if (SelfMinigameViewActive)
			ExitMinigame();
		else
		{
			UpdateBlockStatusMesh(EBlockStatus::Empty);
			BlockStatusMesh->SetVisibility(false);
			BlockStatusActive = false;

			if (IsValid(Pato) && Pato->GetPatoState() == EPatoState::MINIGAME)
				Pato->SetPatoState(EPatoState::IDLE);
		}

		ActiveMinigame = EMinigameType::None;
		return;
	}

	if (!IsValid(Pato) || Pato->GetIsClicked())
		return;

	if (BlockStatusActive)
	{
		if (ElapsedTime > 100.0f)
			ElapsedTime = 0.0f;

		ElapsedTime += DeltaTime;

		FRotator TargetRotation = BlockStatusMesh->GetRelativeRotation();
		TargetRotation.Yaw += DeltaTime * 50.0f;

		const float Offset = RandomSeed * PI;
		FVector NewPos = BlockStatusBaseLocation;
		NewPos.Z += FMath::Sin(ElapsedTime * 2.0f + Offset) * 5.0f;

		BlockStatusMesh->SetRelativeLocation(NewPos);
		BlockStatusMesh->SetRelativeRotation(TargetRotation);
	}

	EPatoState PatoState = Pato->GetPatoState();

	if (ApartmentMinigameActive)
	{
		if (PatoState != EPatoState::IDLE && PatoState != EPatoState::MINIGAME)
			return;

		if (BlockStatusActive && CurrentBlockStatus == EBlockStatus::Minigame)
			return;

		if (MG->GetActiveAptMinigame() == EAptMinigameType::Generator)
			ActiveMinigame = EMinigameType::AptGenerator;
		else
			ActiveMinigame = EMinigameType::AptDumpster;

		UpdateBlockStatusMesh(EBlockStatus::Minigame);

		if (!BlockStatusActive)
			ToggleBlockStatus();

		return;
	}

	if (BlockStatusActive || SelfMinigameViewActive || PatoState != EPatoState::IDLE)
		return;

	if (TimeTillMinigame > 0.0f)
	{
		TimeTillMinigame -= DeltaTime;
		return;
	}

	UpdateBlockStatusMesh(EBlockStatus::Minigame);

	APlayerPawn* Pawn = IsValid(PC) ? Cast<APlayerPawn>(PC->GetPawn()) : nullptr;
	if (IsValid(Pawn) && Pawn->GetSelectedBlock() == this)
		Pawn->EndBlockSelected();

	ToggleBlockStatus();
}

void ABlock::OnGeneratorRepaired()
{
	bool GeneratorRoom = ActiveMinigame == EMinigameType::AptGenerator;
	bool MinigameStatus = CurrentBlockStatus == EBlockStatus::Minigame;
	bool EarlyBlockStatus = MinigameStatus && BlockStatusActive && TimeTillMinigame > 0.0f;

	if (ActiveMinigame == EMinigameType::AptDumpster || (!GeneratorRoom && !EarlyBlockStatus))
		return;

	if (GeneratorRoom && SelfMinigameViewActive)
		ExitMinigame();

	bool BreakerRunning = IsValid(Breaker) && Breaker->GetIsMinigameActive();
	bool TrashRunning = IsValid(TrashC) && TrashC->GetIsMinigameActive();

	if (BreakerRunning || TrashRunning)
	{
		ActiveMinigame = BreakerRunning ? EMinigameType::BlockBreaker : EMinigameType::BlockTrash;
		return;
	}

	ActiveMinigame = EMinigameType::None;

	if (!MinigameStatus)
		return;

	UpdateBlockStatusMesh(EBlockStatus::Empty);
	BlockStatusActive = false;
	BlockStatusMesh->SetVisibility(false);

	if (IsValid(Pato) && Pato->GetPatoState() == EPatoState::MINIGAME)
		Pato->SetPatoState(EPatoState::IDLE);
}

void ABlock::OnLeftClick()
{
	if (!IsValid(PC) || !IsOwned || GridManager->GetIsBuildMode() || MG->GetIsMinigameZoomedIn() || !BlockStatusActive)
		return;

	switch (CurrentBlockStatus)
	{
		case EBlockStatus::Minigame:
		{
			if ((MG->GetIsAptMinigameActive()) && (MG->GetActiveAptMinigame() == EAptMinigameType::Generator))
			{
				AGeneratorMinigame* Generator = Cast<AGeneratorMinigame>(UGameplayStatics::GetActorOfClass(GetWorld(), AGeneratorMinigame::StaticClass()));
				ActiveMinigame = EMinigameType::AptGenerator;
				MinigameZoom(Generator->GetActorLocation());
				return;
			}

			if (Breaker->GetIsMinigameActive())
			{
				ActiveMinigame = EMinigameType::BlockBreaker;
				MinigameZoom(BreakerBoardMesh->GetComponentLocation());
				return;
			}
			else if (TrashC->GetIsMinigameActive())
			{
				ActiveMinigame = EMinigameType::BlockTrash;
				MinigameZoom(BlockMesh->GetComponentLocation());
				return;
			}

			if (!StartRandomMinigame())
				ToggleBlockStatus();

			break;
		}

		case EBlockStatus::Rent:
		{
			float RentAmt = RentComponent->GetCurrentRent();
			CollectRent(RentAmt);
			break;
		}
	}
}

void ABlock::InitializeMinigames()
{
	if (!IsValid(Breaker))
		Breaker = FindComponentByClass<UBreakerMinigame>();

	if (!IsValid(TrashC))
		TrashC = FindComponentByClass<UTrashMinigame>();

	if (IsValid(Breaker))
		Breaker->InitializeBreakerMinigame(BreakerBoardMesh, BreakerSwitchMesh);
}

void ABlock::SetSelfMinigameViewActive(bool MinigameStatus)
{
	SelfMinigameViewActive = MinigameStatus;
}

void ABlock::SetActiveMinigame(EMinigameType Minigame)
{
	ActiveMinigame = Minigame;
}

bool ABlock::StartRandomMinigame()
{
	bool rand = FMath::RandBool();
	//bool rand = true;
	if (rand)
	{
		if (Breaker->StartGame(Pato))
		{
			ActiveMinigame = EMinigameType::BlockBreaker;
			SelfMinigameViewActive = true;
			MinigameZoom(BreakerBoardMesh->GetComponentLocation());
			TimeTillMinigame = FMath::RandRange(MinigameTimerRange.X, MinigameTimerRange.Y);
			return true;
		}
		else
			return false;
	}
	else
	{
		if (TrashC->StartGame(Pato))
		{
			ActiveMinigame = EMinigameType::BlockTrash;
			SelfMinigameViewActive = true;
			MinigameZoom(BlockMesh->GetComponentLocation());
			TimeTillMinigame = FMath::RandRange(MinigameTimerRange.X, MinigameTimerRange.Y);
			return true;
		}
		else
			return false;
	}
}

void ABlock::ExitMinigame()
{
	if (!IsValid(PC) || !IsValid(PC->GetPawn()))
		return;

	//This is here so that when zooming in on trashminigame u dont clip thru the block status and still retain status when exited
	if (CurrentBlockStatus == EBlockStatus::Minigame && ActiveMinigame == EMinigameType::BlockTrash)
		ToggleBlockStatus();

	MG->SetIsMinigameZoomedIn(false);

	APlayerPawn* Pawn = Cast<APlayerPawn>(PC->GetPawn());

	if (IsValid(Pawn))
		Pawn->SetIsBlockSelected(false);


	if (BackButtonWidget)
	{
		BackButtonWidget->RemoveFromParent();
		BackButtonWidget = nullptr;
	}

	if (IsValid(PC) && IsValid(PC->GetPawn()))
	{
		PC->GetPawn()->SetActorRotation(FRotator(0.0f, 90.0f, 0.0f));

		if (ActiveMinigame == EMinigameType::AptGenerator)
			PC->GetPawn()->SetActorLocation(FVector(525.0f, -600.0f, 970.0f));
		else if(OldPos == FVector(0.0f,0.0f,0.0f))
			PC->GetPawn()->SetActorLocation(FVector(0.0f, -1200.0f, 500.0f));
		else
			PC->GetPawn()->SetActorLocation(OldPos);
	}

	SelfMinigameViewActive = false;

	if (!Breaker->GetIsMinigameActive() && !TrashC->GetIsMinigameActive() && !MG->GetIsAptMinigameActive())
	{
		CurrentBlockStatus = EBlockStatus::Empty;
		ActiveMinigame = EMinigameType::None;
		ToggleBlockStatus();
		LM->AddCash(FMath::RandRange(MinigameRewardRange.X, MinigameRewardRange.Y));
	}
}

void ABlock::MinigameZoom(FVector ZoomLocation)
{
	if (!IsValid(PC) || !IsValid(PC->GetPawn()))
		return;

	MG->SetIsMinigameZoomedIn(true);
	SelfMinigameViewActive = true;

	APlayerPawn* Pawn = Cast<APlayerPawn>(PC->GetPawn());

	if (IsValid(Pawn))
		Pawn->SetIsBlockSelected(true);

	FVector Offset;

	BackButtonWidget = CreateWidget<UBackButtonWidget>(GetWorld(), ButtonWidgetClass);

	if (BackButtonWidget)
	{
		BackButtonWidget->ParentBlock = this;
		BackButtonWidget->AddToViewport();
	}

	OldPos = PC->GetPawn()->GetActorLocation();

	switch (ActiveMinigame)
	{
		case EMinigameType::BlockBreaker:

			Offset = CameraOffset[EMinigameType::BlockBreaker];
			break;

		case EMinigameType::BlockTrash:

			PC->GetPawn()->SetActorRotation(FRotator(-40.0f, 90.0f, 0.0f));
			Offset = CameraOffset[EMinigameType::BlockTrash];
			ToggleBlockStatus();
			break;
		
		case EMinigameType::AptDumpster:

			Offset = CameraOffset[EMinigameType::AptDumpster];
			break;
		
		case EMinigameType::AptGenerator:

			Offset = CameraOffset[EMinigameType::AptGenerator];
			break;
	}

	FVector CameraLocation = ZoomLocation + Offset;

	PC->GetPawn()->SetActorLocation(CameraLocation);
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

	if (!IsOwned) // Eats Pato if not owned KNOWN BUG FIX LATER by Reese
		return;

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

UWaypointComponent* ABlock::GetRandomWaypoint(UWaypointComponent* CurrentWaypoint) const
{
	TArray<TObjectPtr<UWaypointComponent>> ResultArray = {};
	for (UWaypointComponent* Waypoint : Waypoints)
	{
		if (Waypoint->GetWaypointType() != EWaypointType::TRANSITION && Waypoint->GetWaypointType() != EWaypointType::DOOR && Waypoint != CurrentWaypoint)
		{
			ResultArray.AddUnique(Waypoint);
		}
	}

	if (ResultArray.Num() < 1)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to find any vaild waypoints in block and current waypoint invalid"));

		if (IsValid(CurrentWaypoint))
			return CurrentWaypoint;
		else
			return nullptr;
	}

	const int32 RandomIndex = FMath::RandRange(0, ResultArray.Num() - 1);
	return ResultArray[RandomIndex];
}

FVector ABlock::GetRandomWaypointPosition(UWaypointComponent* TargetWaypoint) const
{
	if (!IsValid(TargetWaypoint))
	{
		return FVector(0.0f, 0.0f, FloorOffset);
	}

	// Generate a random position within the waypoint radius
	const FVector2D RandomOffset = FMath::RandPointInCircle(TargetWaypoint->GetRadius());

	// Convert waypoint position into Block local space
	const FVector LocalWaypointPosition = GetActorTransform().InverseTransformPosition(TargetWaypoint->GetComponentLocation());

	return LocalWaypointPosition + FVector(RandomOffset.X, RandomOffset.Y, 0.0f);
}

FVector ABlock::GetRandomWaypointInnerPosition(UWaypointComponent* TargetWaypoint) const
{
	if (!IsValid(TargetWaypoint))
	{
		return FVector(0.0f, 0.0f, FloorOffset);
	}

	// Generate a random position within the waypoint radius
	const FVector2D RandomOffset = FMath::RandPointInCircle(TargetWaypoint->GetInnerRadius());

	// Convert waypoint position into Block local space
	const FVector LocalWaypointPosition = GetActorTransform().InverseTransformPosition(TargetWaypoint->GetComponentLocation());

	return LocalWaypointPosition + FVector(RandomOffset.X, RandomOffset.Y, 0.0f);
}

UWaypointComponent* ABlock::GetDoorWaypoint() const
{
	for (UWaypointComponent* Waypoint : Waypoints)
	{
		if (IsValid(Waypoint) && Waypoint->GetWaypointType() == EWaypointType::DOOR)
		{
			return Waypoint;
		}
	}
	
	UE_LOG(LogTemp, Error, TEXT("Failed to get a valid door waypoint"));
	return nullptr;
}

TArray<UWaypointComponent*> ABlock::GetWaypointPath(UWaypointComponent* StartWaypoint, UWaypointComponent* TargetWaypoint) const
{
	TArray<UWaypointComponent*> Path = {};

	//Check the passed in waypoints are valid and are in the block
	if (!IsValid(StartWaypoint) || !IsValid(TargetWaypoint) || !Waypoints.Contains(StartWaypoint) || !Waypoints.Contains(TargetWaypoint))
	{
		return Path;
	}

	//Waypoints to evaluate
	TArray<UWaypointComponent*> ToEvaluate;
	ToEvaluate.Add(StartWaypoint);

	//Evaluated Waypoints
	TSet<UWaypointComponent*> EvaluatedWaypoints;

	//Previous waypoint along the best route
	TMap<UWaypointComponent*, UWaypointComponent*> PreviousWaypoint;

	//Actual distance travelled from the start
	TMap<UWaypointComponent*, float> GScore;
	GScore.Add(StartWaypoint, 0.0f);

	//Estimated total distance to the destination
	TMap<UWaypointComponent*, float> FScore;
	FScore.Add(StartWaypoint, FVector::Dist2D(StartWaypoint->GetComponentLocation(), TargetWaypoint->GetComponentLocation()));

	while (!ToEvaluate.IsEmpty())
	{
		// Find waypoint with lowest estimated total cost
		UWaypointComponent* Current = ToEvaluate[0];

		for (UWaypointComponent* Waypoint : ToEvaluate)
		{
			if (FScore.FindRef(Waypoint) <
				FScore.FindRef(Current))
			{
				Current = Waypoint;
			}
		}

		// Destination reached: reconstruct the path
		if (Current == TargetWaypoint)
		{
			Path.Add(Current);

			while (UWaypointComponent** Previous = PreviousWaypoint.Find(Current))
			{
				Current = *Previous;
				Path.Insert(Current, 0);
			}

			return Path;
		}

		ToEvaluate.Remove(Current);
		EvaluatedWaypoints.Add(Current);

		// Examine every connected waypoint
		for (UWaypointComponent* Neighbour : Current->GetConnectedWaypoints())
		{
			if (!IsValid(Neighbour) || !Waypoints.Contains(Neighbour) || EvaluatedWaypoints.Contains(Neighbour))
			{
				continue;
			}

			// Distance from start through Current to Neighbour
			const float TentativeGScore = GScore.FindRef(Current) + FVector::Dist2D(Current->GetComponentLocation(), Neighbour->GetComponentLocation());

			// Ignore routes that are not improvements
			const float* ExistingGScore = GScore.Find(Neighbour);

			if (ExistingGScore && TentativeGScore >= *ExistingGScore)
			{
				continue;
			}

			// Found a better route to this waypoint
			PreviousWaypoint.Add(Neighbour, Current);
			GScore.Add(Neighbour, TentativeGScore);

			// Estimate distance remaining to destination
			const float HScore = FVector::Dist2D(Neighbour->GetComponentLocation(), TargetWaypoint->GetComponentLocation());

			FScore.Add(Neighbour, TentativeGScore + HScore);

			// Add neighbour to be evaluated
			ToEvaluate.AddUnique(Neighbour);
		}
	}

	UE_LOG(LogTemp, Error, TEXT("No valid path found between waypoints"));
	return Path;
}

UWaypointComponent* ABlock::GetWaypointOfType(EWaypointType Type) const
{
	TArray<UWaypointComponent*> tempWaypoints = {};

	for (UWaypointComponent* Waypoint : Waypoints)
	{
		if (IsValid(Waypoint) && (Waypoint->GetWaypointType() == Type || Type == EWaypointType::ANY))
		{
			tempWaypoints.AddUnique(Waypoint);
		}
	}

	if (!tempWaypoints.IsEmpty())
	{
		return tempWaypoints[FMath::RandRange(0, tempWaypoints.Num() - 1)];
	}

	UE_LOG(LogTemp, Error, TEXT("Failed to get a valid door waypoint"));
	return nullptr;
}

FVector ABlock::GetWaypointPosition(UWaypointComponent* Waypoint, FVector2D Offset) const
{
	if (!IsValid(Waypoint))
	{
		return FVector(0.0f, 0.0f, FloorOffset);
	}

	//Convert waypoint position into Block local space and add the offset to the waypoint position before returning
	const FVector LocalWaypointPosition = GetActorTransform().InverseTransformPosition(Waypoint->GetComponentLocation());
	return LocalWaypointPosition + FVector(Offset.X, Offset.Y, 0.0f);
}

void ABlock::ToggleBlockStatus()
{
	BlockStatusMesh->ToggleVisibility();

	//This is here so that when zooming in on trashminigame u dont clip thru the block status
	if (CurrentBlockStatus == EBlockStatus::Minigame && ActiveMinigame == EMinigameType::BlockTrash)
		return;

	if (BlockStatusActive)
	{
		if (IsValid(Pato))
			Pato->SetPatoState(EPatoState::IDLE);
		BlockStatusActive = false;
	}
	else
	{
		if (IsValid(Pato))
			Pato->SetPatoState(EPatoState::MINIGAME);
		BlockStatusActive = true;
	}
}

void ABlock::UpdateBlockStatusMesh(EBlockStatus Status)
{
	switch (Status)
	{
		case EBlockStatus::Buy:

			BlockStatusMesh->SetStaticMesh(BlockStatusMeshes[EBlockStatus::Buy]);
			BlockStatusMesh->SetRelativeLocation(FVector(0.0f, -95.0f, 45.0f));
			BlockStatusBaseLocation = BlockStatusMesh->GetRelativeLocation();
			CurrentBlockStatus = EBlockStatus::Buy;
			break;

		case EBlockStatus::Minigame:
			
			BlockStatusMesh->SetStaticMesh(BlockStatusMeshes[EBlockStatus::Minigame]);
			BlockStatusMesh->SetRelativeLocation(FVector(0.0f, -95.0f, 45.0f));
			BlockStatusBaseLocation = BlockStatusMesh->GetRelativeLocation();
			BlockStatusMesh->SetRelativeScale3D(FVector(0.2f, 0.2f, 0.2f));
			CurrentBlockStatus = EBlockStatus::Minigame;
			break;

		case EBlockStatus::Rent:

			BlockStatusMesh->SetStaticMesh(BlockStatusMeshes[EBlockStatus::Rent]);
			BlockStatusMesh->SetRelativeLocation(FVector(0.0f, -95.0f, 90.0f));
			BlockStatusBaseLocation = BlockStatusMesh->GetRelativeLocation();
			BlockStatusMesh->SetRelativeScale3D(FVector(2.5f, 2.5f, 2.5f));
			CurrentBlockStatus = EBlockStatus::Rent;
			break;

		case EBlockStatus::None:
			CurrentBlockStatus = EBlockStatus::None;
			BlockStatusMesh->SetRelativeLocation(FVector(0.0f, -95.0f, 45.0f));
			BlockStatusBaseLocation = BlockStatusMesh->GetRelativeLocation();
			BlockStatusMesh->SetRelativeScale3D(FVector(0.2f, 0.2f, 0.2f));
			break;

		default:
			CurrentBlockStatus = EBlockStatus::Empty;
			BlockStatusMesh->SetRelativeLocation(FVector(0.0f, -95.0f, 45.0f));
			BlockStatusBaseLocation = BlockStatusMesh->GetRelativeLocation();
			BlockStatusMesh->SetRelativeScale3D(FVector(0.2f, 0.2f, 0.2f));
	}
}

void ABlock::SetIsOwned(bool Status, int32 NewBlockCost)
{
	if (Status)
	{
		IsOwned = Status;
		UpdateBlockStatusMesh(EBlockStatus::Minigame);
		if (BlockStatusActive)
			ToggleBlockStatus();
		GridManager->UpdateBuyableBlocks(this);
		GridManager->SetBlockCost(NewBlockCost);
		//GridManager->SetRandomColor(this);

		if (!Furniture.IsEmpty())
		{
			for (int32 i = 0; i < DefaultFurniture.Num(); ++i)
			{
				AddFurniture(DefaultFurniture[i]);
			}
			
		}

		SetLightOn(true);
	}
}

void ABlock::StartHover(UMaterialInstanceDynamic* OverlayMat)
{
	BlockMesh->SetOverlayMaterial(OverlayMat);
}

void ABlock::EndHover()
{
	BlockMesh->SetOverlayMaterial(nullptr);
}

void ABlock::AddFurniture(UFurnitureData* Data, bool ReturnItem)
{
	if (!IsValid(Data))
	{
		return;
	}

	EFurnitureType FurnitureType = Data->GetFurnitureType();
	if (FurnitureType == EFurnitureType::Wallpaper)
	{
		TArray<UMaterialInterface*> Materials = Data->GetFurnitureMaterials();
		
		if (Materials.IsEmpty())
		{
			return;
		}
		if (!IsValid(Materials[0]))
		{
			return;
		}

		BlockMaterial = Materials[0];
		BlockMesh->SetMaterial(1, BlockMaterial);
		return;
	}

	if (Furniture.IsEmpty())
	{
		return;
	}

	for (int32 i = 0; i < Furniture.Num(); ++i)
	{
		if (Furniture[i]->GetFurnitureType() != FurnitureType)
		{
			continue;
		}

		//Remove the old furniture's score from the room score
		RoomScore -= Furniture[i]->GetFurnitureScore();
		
		//Update the Room Furniture
		UFurnitureData* OldData = Furniture[i]->GetFurnitureData();
		Furniture[i]->SetFurniture(Data);
		if (ReturnItem && IsValid(OldData) &&IsValid(LM) && IsValid(LM->InventoryRef) && Furniture[i]->GetFurnitureData() == Data)
		{
			LM->InventoryRef->RemoveFromInventory(Data->InventoryItem);
			LM->InventoryRef->AddToInventory(OldData->InventoryItem, 1);
		}

		//Add the new furniture's score to the room score
		RoomScore += Data->GetFurnitureScore();
		
		RentComponent->SetRent(RoomScore);

		if (IsValid(PC))
		{
			if (APlayerPawn* PlayerPawn = Cast<APlayerPawn>(PC->GetPawn()))
			{
				PlayerPawn->UpdateBaseRentWidget(this);
			}
		}

		if(IsValid(Pato))
			Pato->UpdatePatoNeeds(FurnitureType);
		
		return;
	}
}

void ABlock::CollectRent(float RentAmt)
{
	LM->AddCash(FMath::RoundToInt32(RentAmt));

	//Play SoundFX
	if (IsValid(MoneySoundEffect))
	{
		const float Pitch = FMath::FRandRange(0.9f, 1.1f);
		const float Volume = 1.0f;
		UGameplayStatics::PlaySound2D(this, MoneySoundEffect, Volume, Pitch);
		UE_LOG(LogTemp, Log, TEXT("Played Rent Collected Sound"));
	}
	

	SpawnFX(GetBlockMesh()->GetComponentLocation() + FVector(0.0f, -100.0f, 75.0f), CoinEffect, FVector(1.0f));

	CurrentBlockStatus = EBlockStatus::Empty;
	Pato->SetPatoState(EPatoState::IDLE);
	ToggleBlockStatus();
}

void ABlock::SetLightOn(bool LightIsOn)
{
	if (LightIsOn)
	{
		Light->SetIntensity(800.0f);
		LightBlocker->SetVisibility(false);
		return;
	}
	Light->SetIntensity(800.0f);
	LightBlocker->SetVisibility(true);
}

bool ABlock::GetLightOn()const
{
	return !LightBlocker->IsVisible();
}

float ABlock::GetRentTimer()
{
	return RentComponent->GetRentTimer();
}

void ABlock::SetRentTimer(float Timer)
{
	RentComponent->SetRentTimer(Timer);
}

void ABlock::SaveFurnitureData(FSavedBlock& SavedBlock) const
{
	SavedBlock.LightIsOn = GetLightOn();
	SavedBlock.FurnitureSlots.SetNum(Furniture.Num());

	for (int32 i = 0; i < Furniture.Num(); ++i)
	{
		if (IsValid(Furniture[i]))
			SavedBlock.FurnitureSlots[i] = Furniture[i]->GetFurnitureData();
	}

	SavedBlock.Wallpaper = BlockMaterial;
}

void ABlock::RestoreSavedData(const FSavedBlock& SavedBlock, int32 SaveVersion, bool HasGeneratorOutage)
{
	BlockID = SavedBlock.BlockID;
	IsOwned = SavedBlock.IsOwned;
	TimeTillMinigame = SavedBlock.TimeTillMinigame;
	SetRentTimer(SavedBlock.RentTimer);

	if (SaveVersion >= 2)
	{
		for (int32 i = 0; i < SavedBlock.FurnitureSlots.Num(); ++i)
		{
			if (!Furniture.IsValidIndex(i) || !IsValid(Furniture[i]) || SavedBlock.FurnitureSlots[i].IsNull())
				continue;

			UFurnitureData* Data = SavedBlock.FurnitureSlots[i].LoadSynchronous();
			if (IsValid(Data))
				Furniture[i]->SetFurniture(Data);
			else
				UE_LOG(LogTemp, Warning, TEXT("Block %d: furniture asset missing in slot %d"), BlockID, i);
		}
	}
	else if (IsOwned)
	{
		for (UFurnitureData* Data : DefaultFurniture)
			AddFurniture(Data);
	}

	if (UMaterialInterface* SavedWallpaper = SavedBlock.Wallpaper.LoadSynchronous())
	{
		BlockMaterial = SavedWallpaper;
		BlockMesh->SetMaterial(1, SavedWallpaper);
	}



	SetLightOn(SaveVersion >= 2 ? SavedBlock.LightIsOn : IsOwned);

	EBlockStatus Status = SavedBlock.CurrentBlockStatus;
	bool ShowStatus = SavedBlock.BlockStatusActive;
	ActiveMinigame = EMinigameType::None;
	SelfMinigameViewActive = false;

	// Local games reopen as a prompt. Their switch sequences and trash actors are not saved.
	if (SavedBlock.ActiveMinigame == EMinigameType::AptGenerator || SavedBlock.ActiveMinigame == EMinigameType::AptDumpster)
	{
		if (SavedBlock.ActiveMinigame == EMinigameType::AptGenerator && HasGeneratorOutage)
		{
			ActiveMinigame = EMinigameType::AptGenerator;
		}
		else if (Status == EBlockStatus::Minigame)
		{
			Status = EBlockStatus::Empty;
			ShowStatus = false;
		}
	}

	UpdateBlockStatusMesh(Status);
	BlockStatusActive = ShowStatus;
	BlockStatusMesh->SetVisibility(ShowStatus);
}

int32 ABlock::GetFurnitureScore(EFurnitureType Type)
{
	for(AFurniture* Item : Furniture)
	{
		if (Item->GetFurnitureType() == Type)
		{
			return Item->GetFurnitureScore();
		}
	}
	return 0;
}

int32 ABlock::GetRoomScore()
{
	return RoomScore;
}

void ABlock::SpawnFX(FVector SpawnLocation, UNiagaraSystem* Effect, FVector Scale, bool AutoDestroy)
{
	if (!IsValid(Effect))
		return;

	if (!AutoDestroy)
	{
		ActiveFX = UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), Effect, SpawnLocation, FRotator::ZeroRotator, Scale, AutoDestroy, true, ENCPoolMethod::None, true);
	}
	else
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), Effect, SpawnLocation, FRotator::ZeroRotator, Scale, AutoDestroy, true, ENCPoolMethod::None, true);
	}

}

void ABlock::DestroyFX(UNiagaraComponent* Effect)
{
	if (ActiveFX.Get() == Effect)
		ActiveFX = nullptr;

	if (!IsValid(Effect))
		return;

	Effect->SetAutoDestroy(true);
	Effect->Deactivate();
}

void ABlock::ResetBlock()
{
	Pato = nullptr;
	TimeTillMinigame = FMath::RandRange(MinigameTimerRange.X, MinigameTimerRange.Y);
	RentComponent->ResetRent();
	CurrentBlockStatus = EBlockStatus::Empty;
	ActiveMinigame = EMinigameType::None;
	if(BlockStatusActive)
		ToggleBlockStatus();
}