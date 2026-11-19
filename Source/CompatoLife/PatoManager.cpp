// Fill out your copyright notice in the Description page of Project Settings.


#include "PatoManager.h"

#include "Pato.h"
#include "Block.h"
#include "DraggablePato.h"
#include"Interaction.h"
#include"ItemDefinition.h"
#include"GridManager.h"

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

	/*if (IsValid(GridManager))
	{
		for (int i = 0; i < 6; ++i)
		{
			SpawnPato();
		}

		TArray<ABlock*> AvailableBlocks;
		TMap<FIntPoint, ABlock*> Blocks = GridManager->GetListOfBlocks();

		for (const auto& MapEntry : Blocks)
		{
			ABlock* Block = MapEntry.Value;

			if (IsValid(Block) && !IsValid(Block->GetPato()))
			{
				AvailableBlocks.AddUnique(Block);
			}
		}

		UE_LOG(LogTemp, Warning, TEXT("Queued Patos: %d | Empty Blocks: %d"),QueuingPatos.Num(), AvailableBlocks.Num());

		while (!QueuingPatos.IsEmpty() && !AvailableBlocks.IsEmpty())
		{
			int32 RandIndex = FMath::RandRange(0, AvailableBlocks.Num() - 1);
			QueuingPatos[0]->AddToBlock(AvailableBlocks[RandIndex]);
			AvailableBlocks.RemoveAt(RandIndex);
		}

		UE_LOG(LogTemp, Warning, TEXT("Pato List: %d"), PatoList.Num());
	}*/
}

// Called every frame
void APatoManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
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
	if (!IsValid(DraggablePatoClass))
	{
		UE_LOG(LogTemp, Error, TEXT("DraggablePatoClass not valid when spawning Patos"));
		return;
	}

	//Set the spawn location for the draggable Pato off screen on the right
	FTransform SpawnTransform(FRotator::ZeroRotator, SpawnLocation, FVector(1.0f, 1.0f, 1.0f));
	//Set a hidden spawn location for the actual Patos under the floor
	FTransform HiddenSpawnTransform(FRotator::ZeroRotator, FVector(0.0f, 0.0, -1000.0f), FVector(1.0f, 1.0f, 1.0f));

	//Spawn the Draggable Pato at the spawn location
	ADraggablePato* NewDraggablePato = GetWorld()->SpawnActor<ADraggablePato>(DraggablePatoClass, SpawnTransform);
	//Spawn the linked Pato under the floor
	APato* NewPato = GetWorld()->SpawnActor<APato>(PatoClass, HiddenSpawnTransform);

	//Add the Draggable Pato to the Queue of Patos
	AddToPatoQueue(NewDraggablePato);

	//Setup the Draggable Pato's Target Location to the Queue location + the offset for their position in the queue.
	NewDraggablePato->SetTargetLocation(QueueLocation + FVector(0.0f + (QueueOffset * QueuingPatos.IndexOfByKey(NewDraggablePato)), 0.0f, 0.0f));
	//Link the Pato to the Draggable Pato
	NewDraggablePato->SetLinkedPato(NewPato);
	//Set the Draggable Pato to moving to queue state so it moves onto screen when spawned
	NewDraggablePato->SetState(EDraggablePatoState::MOVING_TO_QUEUE);
	//Give the Draggable Pato a reference to the Pato Manager
	NewDraggablePato->SetPatoManager(this);

	//Set the linked Pato's state to spawned so they don't do anything
	NewPato->SetPatoState(EPatoState::SPAWNED);

	//Give the Pato a reference to this PatoManager
	NewPato->SetPatoManager(this);

	//Get the Mesh of the Draggable Pato and Pato
	USkeletalMeshComponent* PatoMesh = NewPato->GetPatoMesh();
	USkeletalMeshComponent* DraggablePatoMesh = NewDraggablePato->GetPatoMesh();


	//If there are materials in the materials array pick one at random and apply it to the Patos
	if (!Materials.IsEmpty())
	{
		int32 RandomColorIndex = FMath::RandRange(0, Materials.Num() - 1);

		if (IsValid(PatoMesh))
		{
			PatoMesh->SetMaterial(0, Materials[RandomColorIndex]);
		}
		if (IsValid(DraggablePatoMesh))
		{
			DraggablePatoMesh->SetMaterial(0, Materials[RandomColorIndex]);
		}
	}
}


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

TArray<ADraggablePato*> APatoManager::GetPatoQueue() const
{
	return QueuingPatos;
}

void APatoManager::AddToPatoQueue(ADraggablePato* DraggablePato)
{
	if(IsValid(DraggablePato))
	{
		QueuingPatos.AddUnique(DraggablePato);
	}
}

void APatoManager::RemoveFromPatoQueue(ADraggablePato* DraggablePato)
{
	if(!IsValid(DraggablePato))
	{
		return;
	}

	if(QueuingPatos.Contains(DraggablePato))
	{
		QueuingPatos.Remove(DraggablePato);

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