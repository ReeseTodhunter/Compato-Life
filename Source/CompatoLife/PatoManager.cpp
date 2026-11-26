// Fill out your copyright notice in the Description page of Project Settings.


#include "PatoManager.h"

#include "Pato.h"
#include "Block.h"
#include"Interaction.h"
#include"ItemDefinition.h"
#include"GridManager.h"
#include "PatoNames.h"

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

	SpawnPatoAndJoinQueue();
	PatoSpawnTimer = FMath::RandRange(MinMaxRandomSpawnTimer.X, MinMaxRandomSpawnTimer.Y);
	PatoLeaveTimer = FMath::RandRange(MinMaxRandomLeaveTimer.X, MinMaxRandomLeaveTimer.Y);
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
		if (PatoLeaveTimer < 0)
			DespawnPatoAndLeaveQueue();
		else
			PatoLeaveTimer -= DeltaTime;
	}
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

	//Set the spawn location for the draggable Pato off screen on the right
	FTransform SpawnTransform(FRotator::ZeroRotator, SpawnLocation, FVector(1.0f, 1.0f, 1.0f));

	//Spawn the Pato offscreen and assign it a random name
	APato* NewPato = GetWorld()->SpawnActor<APato>(PatoClass, SpawnTransform);
	NewPato->SetName(GetRandomPatoName());

	//Add the Pato to the Queue of Patos and set their target location based on queue position
	AddToPatoQueue(NewPato);
	NewPato->SetTargetLocation(QueueLocation + FVector(0.0f + (QueueOffset * QueuingPatos.IndexOfByKey(NewPato)), 0.0f, 0.0f));
	
	//Set the Pato to Spawned State so it queues and give it a reference to the manager
	NewPato->SetPatoState(EPatoState::SPAWNED);
	NewPato->SetPatoManager(this);
	NewPato->RandomisePatoStats();

	//Get the Mesh of the Pato
	USkeletalMeshComponent* PatoMesh = NewPato->GetPatoMesh();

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
			AvailableMaterials.RemoveAt(RandomColorIndex);
		}
	}

	//Assign Random Eye Material
	if (EyeMaterials.IsEmpty())
		return;

	int32 RandomEyeIndex = FMath::RandRange(0, EyeMaterials.Num() - 1);

	PatoMesh->SetMaterial(2, EyeMaterials[RandomEyeIndex]);

	NewPato->SetupEyeMat();
}

bool APatoManager::AddToBlock(APato* Pato, ABlock* Block)
{
	if (!IsValid(Block) || !IsValid(Pato))
	{
		UE_LOG(LogTemp, Error, TEXT("Block or Pato passed into Add to block invalid"));
		return false;
	}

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

		for(int i = 0; i < QueuingPatos.Num(); ++i)
		{
			QueuingPatos[i]->SetTargetLocation(QueueLocation + FVector(0.0f + (QueueOffset * i), 0.0f, 0.0f));
		}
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

	RemovedPato->SetTargetLocation(FVector(0.0f, -2000.0f, 0.0f));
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