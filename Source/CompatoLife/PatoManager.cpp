// Fill out your copyright notice in the Description page of Project Settings.


#include "PatoManager.h"

#include "Pato.h"
#include "Block.h"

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
}

// Called every frame
void APatoManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

APato* APatoManager::SpawnPato()
{
	if (!IsValid(PatoClass))
	{
		UE_LOG(LogTemp, Error, TEXT("PatoClass not valid when spawning Patos"));
		return nullptr;
	}

	FTransform SpawnTransform(FRotator::ZeroRotator, SpawnLocation, FVector(1.0f, 1.0f, 1.0f));
	APato* NewPato = GetWorld()->SpawnActor<APato>(PatoClass, SpawnTransform);

	AddToPatoList(NewPato);
	AddToPatoQueue(NewPato);
	NewPato->SetTargetLocation(QueueLocation + FVector(0.0f + (QueueOffset * QueuingPatos.IndexOfByKey(NewPato)), 0.0f, 0.0f));
	NewPato->SetPatoState(EPatoState::SPAWNED);

	return NewPato;
}

void APatoManager::SetPatoList(TArray<APato*> Patos)
{
	PatoList = Patos;
}

TArray<APato*> APatoManager::GetPatoList() const
{
	if(!PatoList.IsEmpty())
	{
		return PatoList;
	}
	return TArray<APato*> {};
}

void APatoManager::AddToPatoList(APato* Pato)
{
	if(IsValid(Pato))
	{
		if(!PatoList.Contains(Pato))
		{
			PatoList.Add(Pato);
		}
	}
}

void APatoManager::RemoveFromPatoList(APato* Pato)
{
	if (IsValid(Pato))
	{
		if (PatoList.Contains(Pato))
		{
			PatoList.Remove(Pato);
		}
	}
}

void APatoManager::ClearPatoList()
{
	PatoList.Empty();
}

TArray<APato*> APatoManager::GetPatoQueue() const
{
	return QueuingPatos;
}

void APatoManager::AddToPatoQueue(APato* Pato)
{
	if (!IsValid(Pato))
	{
		return;
	}

	if (!QueuingPatos.Contains(Pato))
	{
		QueuingPatos.Add(Pato);
	}
}

void APatoManager::RemoveFromPatoQueue(APato* Pato)
{
	if (!IsValid(Pato))
	{
		return;
	}

	if (QueuingPatos.Contains(Pato))
	{
		QueuingPatos.Remove(Pato);

		for (int i = 0; i < QueuingPatos.Num(); ++i)
		{
			QueuingPatos[i]->SetTargetLocation(QueueLocation + FVector(0.0f + (QueueOffset * i), 0.0f, 0.0f));
		}
	}
}

void APatoManager::ClearPatoQueue()
{
	QueuingPatos.Empty();
}