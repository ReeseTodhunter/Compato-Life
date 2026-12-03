// Fill out your copyright notice in the Description page of Project Settings.


#include "PatoNeeds.h"

#include "Block.h"
#include "ST_PatoStats.h"

// Sets default values for this component's properties
UPatoNeeds::UPatoNeeds()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UPatoNeeds::BeginPlay()
{
	Super::BeginPlay();

	//Setup the initial need amounts
	NeedAmounts.Add(EPatoNeed::Hunger, MAX_NEED);
	NeedAmounts.Add(EPatoNeed::Boredom, MAX_NEED);
	NeedAmounts.Add(EPatoNeed::Social, MAX_NEED);
	NeedAmounts.Add(EPatoNeed::Energy, MAX_NEED);

	DecayRates.Add(EPatoNeed::Hunger, 1);
	DecayRates.Add(EPatoNeed::Boredom, 1);
	DecayRates.Add(EPatoNeed::Social, 1);
	DecayRates.Add(EPatoNeed::Energy, 1);
}


// Called every frame
void UPatoNeeds::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UPatoNeeds::CalculateNeeds(FST_PatoStats PatoStats, ABlock* Block)
{
	DecayRates[EPatoNeed::Hunger] = (1 - (PatoStats.Resilience / 10)) + (1 - (Block->GetFurnitureScore(EFurnitureType::Chair)));
	DecayRates[EPatoNeed::Boredom] = (1 - (PatoStats.Resilience / 10)) + (1 - (Block->GetFurnitureScore(EFurnitureType::TVSet)));
	DecayRates[EPatoNeed::Social] = (1 - (PatoStats.Resilience / 10)) + (1 - (Block->GetFurnitureScore(EFurnitureType::Mirror)));
	DecayRates[EPatoNeed::Energy] = (1 - (PatoStats.Resilience / 10)) + (1 - (Block->GetFurnitureScore(EFurnitureType::Bed)));
}

void UPatoNeeds::UpdateNeeds(float DeltaTime) 
{
	DecayNeed(DeltaTime, EPatoNeed::Hunger);
	DecayNeed(DeltaTime, EPatoNeed::Boredom);
	DecayNeed(DeltaTime, EPatoNeed::Social);
	DecayNeed(DeltaTime, EPatoNeed::Energy);
}

void UPatoNeeds::DecayNeed(float DeltaTime, EPatoNeed Need)
{
	if (NeedAmounts.Contains(Need) && DecayRates.Contains(Need))
	{
		if (NeedAmounts[Need] > 0)
		{
			NeedAmounts[Need] -= (DecayRates[Need] * DeltaTime);
		}
	}
}

void UPatoNeeds::SetNeed(EPatoNeed Need, float Amount)
{
	if (NeedAmounts.Contains(Need))
	{
		NeedAmounts[Need] = Amount;
	}
}

float UPatoNeeds::GetNeedAmount(EPatoNeed Need) const
{
	if (!NeedAmounts.Contains(Need))
	{
		return 0;
	}

	return NeedAmounts[Need];
}

TMap<EPatoNeed, float> UPatoNeeds::GetNeedAmounts() const
{
	return NeedAmounts;
}

bool UPatoNeeds::HasEmptyNeed() const
{
	//Get each need amount from the need amounts map
	for (const auto& Need : NeedAmounts)
	{
		//Return true is any need is 0
		if (Need.Value <= 0.0f)
		{
			return true;
		}
	}
	//Return false if non of the Pato's needs are 0
	return false;
}