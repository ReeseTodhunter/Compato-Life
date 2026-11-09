// Fill out your copyright notice in the Description page of Project Settings.


#include"InteractionLibrary.h"

#include"Interaction.h"
#include"ItemDefinition.h"
#include"Block.h"
#include"Pato.h"

UInteraction* UInteractionLibrary::GetInteraction(const APato* Pato, const APato* Target, const ABlock* Block) const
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