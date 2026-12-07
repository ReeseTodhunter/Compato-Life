// Fill out your copyright notice in the Description page of Project Settings.


#include "PatoNeeds.h"

#include "Block.h"
#include "Pato.h"
#include "ST_PatoStats.h"

#include "Engine/Engine.h"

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

	//Setup Owner Block
	AActor* ComponentOwner = GetOwner();
	APato* Pato = Cast<APato>(ComponentOwner);

	if (IsValid(Pato))
		Home = Pato->GetHomeBlock();

	CurrentLeaveTimer = DefaultLeaveTimer;
}


// Called every frame
void UPatoNeeds::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!IsValid(Home))
	{
		AActor* ComponentOwner = GetOwner();
		APato* Pato = Cast<APato>(ComponentOwner);

		if (IsValid(Pato))
			Home = Pato->GetHomeBlock();
	}

	if (IsValid(Home))
	{
		if (GEngine)
		{
			FString DebugText = FString::Printf(
				TEXT("Hunger: %.0f/100 | Decay: %.2f\nBoredom: %.0f/100 | Decay: %.2f\nSocial: %.0f/100 | Decay: %.2f\nEnergy: %.0f/100 | Decay: %.2f"),
				GetNeedAmount(EPatoNeed::Hunger), GetDecayRate(EPatoNeed::Hunger),
				GetNeedAmount(EPatoNeed::Boredom), GetDecayRate(EPatoNeed::Boredom),
				GetNeedAmount(EPatoNeed::Social), GetDecayRate(EPatoNeed::Social),
				GetNeedAmount(EPatoNeed::Energy), GetDecayRate(EPatoNeed::Energy)
			);

			GEngine->AddOnScreenDebugMessage(static_cast<uint64>(GetUniqueID()), 0.0f, FColor::White, DebugText);
		}
	}

	//If PatoNeed empty start Delay and pause NeedDecay
	if (HasEmptyNeed())
	{
		CurrentLeaveTimer -= DeltaTime;

		if (CurrentLeaveTimer < 0.0f)
		{
			//Pato Leaves Block
		}

		return;
	}

	//Decay Needs per tick
	APato* Pato = Cast<APato>(GetOwner());
	if(Pato->GetPatoState() == EPatoState::IDLE || Pato->GetPatoState() == EPatoState::SELECTED)
		UpdateNeeds(DeltaTime);
}

void UPatoNeeds::CalculateNeeds(FST_PatoStats PatoStats, ABlock* Block, EFurnitureType FurnitureType)
{
	if (FurnitureType == EFurnitureType::Chair)
		DecayRates[EPatoNeed::Hunger] = (1 - (PatoStats.Resilience / 10.0f)) * 0.3f + (1 - (Block->GetFurnitureScore(EFurnitureType::Chair) / 10.0f)) * 0.7f;
	else if(FurnitureType == EFurnitureType::TVSet)
		DecayRates[EPatoNeed::Boredom] = (1 - (PatoStats.Creativity / 10.0f)) * 0.3f + (1 - (Block->GetFurnitureScore(EFurnitureType::TVSet) / 10.0f)) * 0.7f;
	else if(FurnitureType == EFurnitureType::Mirror)
		DecayRates[EPatoNeed::Social] = (1 - (PatoStats.Charisma / 10.0f)) * 0.3f + (1 - (Block->GetFurnitureScore(EFurnitureType::Mirror) / 10.0f)) * 0.7f;
	else if(FurnitureType == EFurnitureType::Bed)
		DecayRates[EPatoNeed::Energy] = (1 - (PatoStats.Dexterity / 10.0f)) * 0.3f + (1 - (Block->GetFurnitureScore(EFurnitureType::Bed) / 10.0f)) * 0.7f;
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

float UPatoNeeds::GetDecayRate(EPatoNeed Need)
{
	return DecayRates[Need];
}

void UPatoNeeds::SetNeed(EPatoNeed Need, float Amount)
{
	if (NeedAmounts.Contains(Need))
	{
		NeedAmounts[Need] = Amount;
	}

	ResetLeaveTimer();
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

TArray<EPatoNeed> UPatoNeeds::GetEmptyNeeds() const
{
	TArray<EPatoNeed> tempPatoNeeds;

	//Get each need amount from the need amounts map
	for (const auto& Need : NeedAmounts)
	{
		//Return true is any need is 0
		if (Need.Value <= 0.0f)
		{
			tempPatoNeeds.Add(Need.Key);
		}
	}

	return tempPatoNeeds;
}

void UPatoNeeds::AddNeed(EPatoNeed Need, float Amount)
{
	if (NeedAmounts.Contains(Need))
	{
		NeedAmounts[Need] += Amount;
	}

	NeedAmounts[Need] = FMath::Clamp(NeedAmounts[Need], 0.0f, MAX_NEED);

	if (NeedAmounts[Need] >= MAX_NEED && IsValid(GetOwner()))
	{
		APato* Pato = Cast<APato>(GetOwner());

		if (IsValid(Pato) && Pato->GetPatoState() != EPatoState::INTERACTING)
			Pato->ResetPatoNeedyState();
	}
	
	ResetLeaveTimer();
}

void UPatoNeeds::ResetLeaveTimer()
{
	CurrentLeaveTimer = DefaultLeaveTimer;
}