// Fill out your copyright notice in the Description page of Project Settings.


#include "PatoManager.h"

#include "CompatoSaveGame.h"

#include "PatoNeeds.h"
#include "Pato.h"
#include "PatoNames.h"
#include"Interaction.h"

#include"ItemDefinition.h"
#include "Block.h"
#include"GridManager.h"

#include "LevelManager.h"
#include "WaypointComponent.h"
#include "OutsideWaypoint.h"

#include "Components/SkeletalMeshComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "EngineUtils.h"


// Sets default values
APatoManager::APatoManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void APatoManager::BeginPlay()
{
	Super::BeginPlay();

	SetActorTickEnabled(false);

	ULevelManager* LM = GetGameInstance()->GetSubsystem<ULevelManager>();
	if (IsValid(LM) && LM->IsGameplayStarted)
		LM->RegisterGameplayActor(this);

	//Find the Outside Waypoints
	FindOutsideWaypoints();

	if (IsValid(LM) && LM->IsGameplayStarted)
	{
		for (int32 i = 0; i < 7; ++i)
		{
			SpawnPatoAndJoinQueue();
		}
	}
}

// Called every frame
void APatoManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (PatoSpawnTimer < 0)
		SpawnPatoAndJoinQueue();
	else
		PatoSpawnTimer -= DeltaTime;

	if (!QueuingPatos.IsEmpty())
	{
		//if (PatoLeaveTimer < 0)
			//DespawnPatoAndLeaveQueue();
		//else
			//PatoLeaveTimer -= DeltaTime;
	}
}

void APatoManager::StartPatoQueue()
{
	PatoLeaveTimer = FMath::RandRange(MinMaxRandomLeaveTimer.X, MinMaxRandomLeaveTimer.Y);
	SpawnPatoAndJoinQueue();
	SetActorTickEnabled(true);
}

void APatoManager::SetGridManager(AGridManager* Grid)
{
	if (IsValid(Grid))
	{
		GridManager = Grid;
	}
}

void APatoManager::SpawnPato()
{
	if (!IsValid(PatoClass))
	{
		UE_LOG(LogTemp, Error, TEXT("PatoClass not valid when spawning Patos"));
		return;
	}

	if (SpawnWaypoints.Num() < 1)
	{
		UE_LOG(LogTemp, Error, TEXT("No waypoints to spawn the Pato at"));
		return;
	}

	float RandomIndex = FMath::RandRange(0, SpawnWaypoints.Num() - 1);

	//Set the spawn location for the draggable Pato off screen on the right
	FTransform SpawnTransform(FRotator::ZeroRotator, SpawnWaypoints[RandomIndex]->GetPositionInWaypoint(), FVector(1.0f, 1.0f, 1.0f));

	//Spawn the Pato offscreen and assign it a random name
	APato* NewPato = GetWorld()->SpawnActor<APato>(PatoClass, SpawnTransform);
	NewPato->SetName(GetRandomPatoName());

	//Add the Pato to the Queue of Patos and set their target location based on queue position
	AddToPatoQueue(NewPato);
	//NewPato->SetTargetLocation(QueueLocation + FVector(0.0f + (QueueOffset * QueuingPatos.IndexOfByKey(NewPato)), 0.0f, 0.0f));
	
	//Set New Pato's Current Waypoint and Target Waypoint
	NewPato->SetCurrentOutsideWaypoint(SpawnWaypoints[RandomIndex]);

	//Get Next waypoint for the new pato to target
	AOutsideWaypoint* NextWaypoint = SpawnWaypoints[RandomIndex]->GetNextWaypoint();
	NewPato->SetTargetOutsideWaypoint(NextWaypoint);
	NewPato->SetTargetLocation(NextWaypoint->GetPositionInWaypoint());

	//Set the Pato to Spawned State so it queues and give it a reference to the manager
	NewPato->SetPatoState(EPatoState::SPAWNED);
	NewPato->SetPatoManager(this);
	
	RandomisePato(NewPato);
}

bool APatoManager::AddToBlock(APato* Pato, ABlock* Block)
{
	if (!IsValid(Block) || !IsValid(Pato))
	{
		UE_LOG(LogTemp, Error, TEXT("Block or Pato passed into Add to block invalid"));
		return false;
	}

	if (!Block->GetIsOwned() || IsValid(Block->GetPato()))
		return false;

	// Check whether the Block already has a Pato
	if (IsValid(Block->GetPato()))
	{
		UE_LOG(LogTemp, Warning, TEXT("Block already occupied!"));
		return false;
	}
	//Remove the Pato from the Queue first
	RemoveFromPatoQueue(Pato);

	//Add the Pato to the empty Block
	Block->AddPatoToBlock(Pato);

	//Add the Pato to the list of Pato's once it's in a block
	AddToPatoList(Pato);

	//Set the Pato to Idle behaviour
	Pato->SetPatoState(EPatoState::IDLE);

	UE_LOG(LogTemp, Log, TEXT("Pato successfully added to Block!"));

	
	return true;
}

#pragma region Pato List Management
TArray<APato*> APatoManager::GetPatoList() const
{
	if(!PatoList.IsEmpty())
	{
		return PatoList;
	}
	return TArray<APato*> {};
}

void APatoManager::SetPatoList(TArray<APato*> Patos)
{
	PatoList = Patos;
}

void APatoManager::AddToPatoList(APato* Pato)
{
	if(IsValid(Pato))
	{
		PatoList.AddUnique(Pato);
		Pato->SetPatoID(NextPatoID);
		++NextPatoID;
	}
}

void APatoManager::RemoveFromPatoList(APato* Pato)
{
	if(IsValid(Pato) && PatoList.Contains(Pato))
	{
		PatoList.Remove(Pato);
	}
}

void APatoManager::ClearPatoList()
{
	PatoList.Empty();
}
#pragma endregion

#pragma region Queue Management
TArray<APato*> APatoManager::GetPatoQueue() const
{
	return QueuingPatos;
}

void APatoManager::AddToPatoQueue(APato* Pato)
{
	if(IsValid(Pato))
	{
		QueuingPatos.AddUnique(Pato);
	}
}

void APatoManager::RemoveFromPatoQueue(APato* Pato)
{
	if(!IsValid(Pato))
	{
		return;
	}

	if(QueuingPatos.Contains(Pato))
	{
		QueuingPatos.Remove(Pato);

		/*for(int i = 0; i < QueuingPatos.Num(); ++i)
		{
			QueuingPatos[i]->SetTargetLocation(QueueLocation + FVector(0.0f + (QueueOffset * i), 0.0f, 0.0f));
		}*/
	}
}

void APatoManager::ClearPatoQueue()
{
	QueuingPatos.Empty();
}

void APatoManager::SpawnPatoAndJoinQueue()
{
	int RandomPatoCount = FMath::RandRange(2, 4);

	float RandomDelay = 0.0f;

	for (int i = 0; i < RandomPatoCount; i++)
	{
		FTimerHandle TimerHandle;
		RandomDelay += FMath::FRandRange(0.25f, 0.5f);

		GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &APatoManager::SpawnPato, RandomDelay, false);

		InSpawnOffsetTimers.Add(TimerHandle);
	}

	PatoSpawnTimer = FMath::RandRange(MinMaxRandomSpawnTimer.X, MinMaxRandomSpawnTimer.Y);
}

void APatoManager::DespawnPatoAndLeaveQueue()
{
	if (QueuingPatos.IsEmpty())
		return;

	APato* RemovedPato = QueuingPatos[0];
	RemoveFromPatoQueue(RemovedPato);

	RemovedPato->SetTargetLocation(QueueLeaveLocation);
	RemovedPato->SetPatoState(EPatoState::LEAVING);

	PatoLeaveTimer = FMath::RandRange(MinMaxRandomLeaveTimer.X, MinMaxRandomLeaveTimer.Y);
}

#pragma endregion

UInteraction* APatoManager::GetInteraction(const APato* Pato, const APato* Target, const ABlock* Block) const
{
	TArray<TObjectPtr<UInteraction>> AvailableInteractions = {};
	TArray<UItemDefinition*> Items = {};

	int32 Compatibility = Pato->GetPatoStats().Compatibility[Target];
	int32 Chemistry = Pato->GetPatoStats().Chemistry[Target];

	AvailableInteractions = NeutralInteractions;

	////If the Patos have low compatibility or bad chemistry add the good interactions
	if (Compatibility <= 20 || Chemistry < 0)
	{
		for (UInteraction* BadInt : BadInteractions)
		{
			AvailableInteractions.AddUnique(BadInt);
		}
	}

	//If the Patos have high compatibility or good chemistry add the good interactions
	if (Compatibility >= 60 || Chemistry >= 60)
	{
		for (UInteraction* GoodInt : GoodInteractions)
		{
			AvailableInteractions.AddUnique(GoodInt);
		}
	}

	//Get the Pato's equipped items and add any special interactions tied to them to the available interactions
	Items = Pato->GetEquippedItems();
	if (!Items.IsEmpty())
	{
		for (UItemDefinition* Item : Items)
		{
			if (SpecialInteractions.Contains(Item))
			{
				AvailableInteractions.AddUnique(SpecialInteractions[Item]);
			}
		}
	}

	//If no available interactions throw an error and return a nullptr
	if (AvailableInteractions.IsEmpty())
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to find an available interaction"));
		return nullptr;
	}

	//Get a random interaction from the available interactions
	int32 random = FMath::RandRange(0, AvailableInteractions.Num() - 1);
	UInteraction* Interaction = AvailableInteractions[random];

	return Interaction;
}

UAnimSequence* APatoManager::GetDraggingAnimation()const
{
	if (!IsValid(GrabbedAnimation))
	{
		UE_LOG(LogTemp, Error, TEXT("No Grabbed Animation On Pato Manager"));
		return nullptr;
	}

	return GrabbedAnimation;
}

FString APatoManager::GetRandomPatoName() const
{
	if (!IsValid(PatoNameData) || PatoNameData->Names.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("No valid Pato Names found"));
		return TEXT("");
	}

	//Get a random name from the array of names
	int32 RandomNameIndex = FMath::RandRange(0, PatoNameData->Names.Num() - 1);
	return PatoNameData->Names[RandomNameIndex];
}

void APatoManager::SetPatoColorAndEye(APato* Pato, int32 ColorID, int32 EyeID)
{
	if (!IsValid(Pato))
		return;

	USkeletalMeshComponent* PatoMesh = Pato->GetPatoMesh();
	if (!IsValid(PatoMesh))
		return;

	if (Materials.IsValidIndex(ColorID) && IsValid(Materials[ColorID]))
	{
		PatoMesh->SetMaterial(0, Materials[ColorID]);
		Pato->SetPatoColorID(ColorID);
	}

	if (EyeMaterials.IsValidIndex(EyeID) && IsValid(EyeMaterials[EyeID]))
	{
		PatoMesh->SetMaterial(2, EyeMaterials[EyeID]);
		Pato->SetPatoEyeID(EyeID);
		Pato->SetupEyeMat();
	}
}

void APatoManager::PatoSaveData(UCompatoSaveGame* Save)
{
	if (!IsValid(Save))
		return;

	Save->SavedPatos.Empty();

	for (APato* Pato : PatoList)
	{
		if (!IsValid(Pato) || Pato->GetPatoID() == -1)
			continue;

		FSavedPato SavedPato;

		SavedPato.PatoName = Pato->GetName();
		SavedPato.PatoID = Pato->GetPatoID();
		SavedPato.PatoState = Pato->GetPatoState();
		SavedPato.PatoColorID = Pato->GetPatoColorID();
		SavedPato.PatoEyeID = Pato->GetPatoEyeID();

		ABlock* HomeBlock = Pato->GetHomeBlock();

		SavedPato.HomeBlockID = IsValid(HomeBlock) ? HomeBlock->GetBlockID() : -1;

		FST_PatoStats Stats = Pato->GetPatoStats();

		SavedPato.Charisma = Stats.Charisma;
		SavedPato.Creativity = Stats.Creativity;
		SavedPato.Intelligence = Stats.Intelligence;
		SavedPato.Dexterity = Stats.Dexterity;
		SavedPato.Resilience = Stats.Resilience;

		for (const TPair<TObjectPtr<APato>, int32>& Pair : Stats.Chemistry)
		{
			APato* OtherPato = Pair.Key.Get();

			if (!IsValid(OtherPato))
				continue;

			SavedPato.Chemistry.Add(OtherPato->GetPatoID(), Pair.Value);
		}

		UPatoNeeds* Needs = Pato->FindComponentByClass<UPatoNeeds>();

		if (IsValid(Needs))
		{
			SavedPato.Hunger = Needs->GetNeedAmount(EPatoNeed::Hunger);
			SavedPato.Boredom = Needs->GetNeedAmount(EPatoNeed::Boredom);
			SavedPato.Social = Needs->GetNeedAmount(EPatoNeed::Social);
			SavedPato.Energy = Needs->GetNeedAmount(EPatoNeed::Energy);
		}

		Save->SavedPatos.Add(SavedPato);
	}
}

void APatoManager::RestoreSavedPatoData(APato* Pato, const FSavedPato& SavedPato)
{
	if (!IsValid(Pato) || !IsValid(GridManager))
		return;

	Pato->SetName(SavedPato.PatoName);
	SetPatoColorAndEye(Pato, SavedPato.PatoColorID, SavedPato.PatoEyeID);

	Pato->SetPatoID(SavedPato.PatoID);
	Pato->SetPatoManager(this);

	FST_PatoStats Stats;

	Stats.Charisma = SavedPato.Charisma;
	Stats.Creativity = SavedPato.Creativity;
	Stats.Intelligence = SavedPato.Intelligence;
	Stats.Dexterity = SavedPato.Dexterity;
	Stats.Resilience = SavedPato.Resilience;

	Pato->SetPatoTraits(Stats);

	UPatoNeeds* Needs = Pato->FindComponentByClass<UPatoNeeds>();

	if (!IsValid(Needs))
		return;

	Needs->SetNeed(EPatoNeed::Hunger, SavedPato.Hunger);
	Needs->SetNeed(EPatoNeed::Boredom, SavedPato.Boredom);
	Needs->SetNeed(EPatoNeed::Social, SavedPato.Social);
	Needs->SetNeed(EPatoNeed::Energy, SavedPato.Energy);
}

void APatoManager::RestoreSavedPatos(UCompatoSaveGame* Save)
{
	if (!IsValid(Save) || !IsValid(GridManager) || !PatoClass)
		return;

	TMap<int32, APato*> ResidentsByID;
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// Restore the residents in their own rooms
	for (const FSavedPato& SavedPato : Save->SavedPatos)
	{
		ABlock* HomeBlock = GridManager->GetBlockAtID(SavedPato.HomeBlockID);
		if (SavedPato.PatoID < 0 || ResidentsByID.Contains(SavedPato.PatoID) || !IsValid(HomeBlock) || !HomeBlock->GetIsOwned() || IsValid(HomeBlock->GetPato()))
		{
			UE_LOG(LogTemp, Error, TEXT("Cannot place Pato %d in saved block %d"), SavedPato.PatoID, SavedPato.HomeBlockID);
			continue;
		}

		if (!IsValid(HomeBlock->GetDoorWaypoint()))
		{
			UE_LOG(LogTemp, Error, TEXT("Block %d has no door for Pato %d"), SavedPato.HomeBlockID, SavedPato.PatoID);
			continue;
		}

		APato* Pato = GetWorld()->SpawnActor<APato>(PatoClass, HomeBlock->GetActorLocation(), FRotator::ZeroRotator, SpawnParams);
		if (!IsValid(Pato))
		{
			UE_LOG(LogTemp, Error, TEXT("Could not spawn saved Pato %d"), SavedPato.PatoID);
			continue;
		}

		RestoreSavedPatoData(Pato, SavedPato);
		HomeBlock->AddPatoToBlock(Pato);

		if (Pato->GetHomeBlock() != HomeBlock || HomeBlock->GetPato() != Pato || Pato->GetAttachParentActor() != HomeBlock)
		{
			UE_LOG(LogTemp, Error, TEXT("Pato %d failed to attach to block %d"), SavedPato.PatoID, SavedPato.HomeBlockID);
			Pato->Destroy();
			continue;
		}

		EBlockStatus Status = HomeBlock->GetCurrentBlockStatus();
		bool HasRoomTask = HomeBlock->GetBlockStatusActive() && (Status == EBlockStatus::Minigame || Status == EBlockStatus::Rent);
		Pato->SetPatoState(HasRoomTask ? EPatoState::MINIGAME : EPatoState::IDLE);

		PatoList.AddUnique(Pato);
		ResidentsByID.Add(SavedPato.PatoID, Pato);
		NextPatoID = FMath::Max(NextPatoID, SavedPato.PatoID + 1);
	}

	// All saved IDs can now be resolved
	for (const FSavedPato& SavedPato : Save->SavedPatos)
	{
		APato* Pato = ResidentsByID.FindRef(SavedPato.PatoID);
		if (!IsValid(Pato))
			continue;

		for (const TPair<int32, int32>& Pair : SavedPato.Chemistry)
		{
			APato* OtherPato = ResidentsByID.FindRef(Pair.Key);
			if (!IsValid(OtherPato) || OtherPato == Pato)
				continue;

			Pato->CheckCompatibility(OtherPato);
			Pato->SetSavedChemistry(OtherPato, Pair.Value);
		}
	}
}

void APatoManager::FindOutsideWaypoints()
{
	//Clear the array of outside waypoints
	SpawnWaypoints.Empty();
	OutsideWaypoints.Empty();

	//Find all outside waypoints in the world and add them to the array
	for (TActorIterator<AOutsideWaypoint> Iteractor(GetWorld()); Iteractor; ++Iteractor)
	{
		if (IsValid(*Iteractor))
		{
			OutsideWaypoints.Add(*Iteractor);
			if (Iteractor->GetWaypointType() == EOutsideWaypointType::SPAWN)
			{
				SpawnWaypoints.Add(*Iteractor);
			}
		}
	}

	UE_LOG(LogTemp, Log, TEXT("Found %d Spawn Waypoints"), SpawnWaypoints.Num());
}

void APatoManager::RandomisePato(APato* Pato)
{
	Pato->RandomisePatoStats();

	//Get the Mesh of the Pato
	USkeletalMeshComponent* PatoMesh = Pato->GetPatoMesh();

	//If there are materials in the materials array pick one at random and apply it to the Pato
	if (!Materials.IsEmpty())
	{
		if (AvailableMaterials.IsEmpty())
		{
			AvailableMaterials = Materials;
		}

		int32 RandomColorIndex = FMath::RandRange(0, AvailableMaterials.Num() - 1);

		if (IsValid(PatoMesh))
		{
			PatoMesh->SetMaterial(0, AvailableMaterials[RandomColorIndex]);
			int32 Index = Materials.Find(AvailableMaterials[RandomColorIndex]);
			Pato->SetPatoColorID(Index);
			AvailableMaterials.RemoveAt(RandomColorIndex);
		}
	}

	//Assign Random Eye Material
	if (EyeMaterials.IsEmpty())
		return;

	int32 RandomEyeIndex = FMath::RandRange(0, EyeMaterials.Num() - 1);

	PatoMesh->SetMaterial(2, EyeMaterials[RandomEyeIndex]);
	Pato->SetPatoEyeID(RandomEyeIndex);
	Pato->SetupEyeMat();
}