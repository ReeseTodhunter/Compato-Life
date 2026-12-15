// Fill out your copyright notice in the Description page of Project Settings.


#include "PatoNeeds.h"

#include "Block.h"
#include "Pato.h"
#include "ST_PatoStats.h"
#include "Patocon.h"

#include "Components/WidgetComponent.h"
#include "Engine/Engine.h"

// Sets default values for this component's properties
UPatoNeeds::UPatoNeeds()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void UPatoNeeds::BeginPlay()
{
	Super::BeginPlay();

	//Setup the initial need amounts
	NeedAmounts.Add(EPatoNeed::Hunger, MAX_NEED / 2.0f);
	NeedAmounts.Add(EPatoNeed::Boredom, MAX_NEED / 2.0f);
	NeedAmounts.Add(EPatoNeed::Social, MAX_NEED / 2.0f);
	NeedAmounts.Add(EPatoNeed::Energy, MAX_NEED / 2.0f);

	DecayRates.Add(EPatoNeed::Hunger, 1);
	DecayRates.Add(EPatoNeed::Boredom, 1);
	DecayRates.Add(EPatoNeed::Social, 1);
	DecayRates.Add(EPatoNeed::Energy, 1);

	//Setup Owner Block
	APato* Pato = Cast<APato>(GetOwner());

	if (IsValid(Pato))
		Home = Pato->GetHomeBlock();

	CurrentLeaveTimer = DefaultLeaveTimer;
}


// Called every frame
void UPatoNeeds::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	APato* Pato = Cast<APato>(GetOwner());

	if (!IsValid(Home) || IsValid(Pato))
		Home = Pato->GetHomeBlock();

	//If PatoNeed empty start Delay and pause NeedDecay
	if (HasEmptyNeed())
	{
		CurrentLeaveTimer -= DeltaTime;

		if (CurrentLeaveTimer < 0.0f)
		{
			Pato->SetPatoState(EPatoState::LEAVING);
		}
	}

	float TotalNeedAmount = 0.0f;
	float PenaltyPercent = 0.0f;

	for (const auto& Need : NeedAmounts)
	{
		if (Need.Value < 0.0f)
			PenaltyPercent += 0.1f;

		TotalNeedAmount += Need.Value;
	}

	Happiness = TotalNeedAmount / NeedAmounts.Num();
	Happiness -= Happiness * PenaltyPercent;

	if (!PatoconVisible)
		PatoconCooldownRemaining = FMath::Max(0.0f, PatoconCooldownRemaining - DeltaTime);
	
	//Remove Patocon if the Active Need is at least 65%
	if ((NeedAmounts.Contains(ActiveNeed) && NeedAmounts[ActiveNeed] >= MAX_NEED * 0.65f))
		PatoconTimer = 0.0f;

	//Decay Needs per tick
	if (Pato->GetPatoState() == EPatoState::IDLE || Pato->GetPatoState() == EPatoState::SELECTED)
	{
		UpdateNeeds(DeltaTime);
		if (!PatoconVisible && PatoconCooldownRemaining <= 0.0f)
			RandomPatocon();
	}

	if (IsValid(PatoconComponent) && PatoconVisible)
	{
		if (ActiveNeed != EPatoNeed::None)
		{
			UPatocon* PatoconWidget = Cast<UPatocon>(PatoconComponent->GetUserWidgetObject());

			float NeedPer = GetNeedAmount(ActiveNeed) / 100.0f;

			PatoconWidget->UpdateBar(NeedPer);
		}

		PatoconTimer -= DeltaTime;

		if (PatoconTimer <= 0.0f)
		{
			PatoconComponent->SetHiddenInGame(true);
			PatoconVisible = false;
			PatoconCooldownRemaining = FMath::FRandRange(PatoconCooldownRange.X, PatoconCooldownRange.Y);
		}
	}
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
			if(Need == EPatoNeed::Hunger)
				NeedAmounts[Need] -= (DecayRates[Need] * DeltaTime * 0.35f);
			else
				NeedAmounts[Need] -= (DecayRates[Need] * DeltaTime * 0.5f);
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

void UPatoNeeds::SetHappiness(float NewHappiness)
{
	Happiness = NewHappiness;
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
	if (!NeedAmounts.Contains(Need))
		return;

	NeedAmounts[Need] += Amount;

	NeedAmounts[Need] = FMath::Clamp(NeedAmounts[Need], 0.0f, MAX_NEED);

	if (NeedAmounts[Need] >= MAX_NEED)
	{
		APato* Pato = Cast<APato>(GetOwner());

		if (IsValid(Pato) && Pato->GetPatoState() == EPatoState::NEEDY && Pato->GetActiveNeed() == Need)
		{
			Pato->ResetPatoNeedyState();
		}
	}

	ResetLeaveTimer();
}

void UPatoNeeds::ResetLeaveTimer()
{
	CurrentLeaveTimer = DefaultLeaveTimer;
}

void UPatoNeeds::RandomPatocon(EPatoNeed ActivatedNeed)
{
	if (ActivatedNeed != EPatoNeed::None)
	{
		ActiveNeed = ActivatedNeed;

		float RandomTimer = 1000.0f;

		switch (ActiveNeed)
		{
			case EPatoNeed::Boredom:
				SpawnPatocon(FText::FromString(UTF8_TO_TCHAR(u8"\U0001F4FA")), RandomTimer);
				break;

			case EPatoNeed::Energy:
				SpawnPatocon(FText::FromString(UTF8_TO_TCHAR(u8"\U0001F6CF")), RandomTimer);
				break;

			case EPatoNeed::Hunger:
				SpawnPatocon(FText::FromString(UTF8_TO_TCHAR(u8"\U0001F35E")), RandomTimer);
				break;

			case EPatoNeed::Social:
				SpawnPatocon(FText::FromString(UTF8_TO_TCHAR(u8"\U0001F425")), RandomTimer);
				break;

			default:
				break;
		}

		return;
	}

	if (PatoconVisible || PatoconCooldownRemaining > 0.0f)
		return;

	TArray<EPatoNeed> tempPatoNeeds;

	//Get each need amount from the need amounts map
	for (const auto& Need : NeedAmounts)
	{
		//Return true is any need is 35% or lower
		if (Need.Value <= MAX_NEED * PatoconThreshold)
		{
			tempPatoNeeds.Add(Need.Key);
		}
	}

	if (tempPatoNeeds.IsEmpty())
		return;

	int32 RandomIndex = FMath::RandRange(0, tempPatoNeeds.Num() - 1);
	float RandomTimer = 1000.0f;

	ActiveNeed = tempPatoNeeds[RandomIndex];

	switch (ActiveNeed)
	{
		case EPatoNeed::Boredom:
			SpawnPatocon(FText::FromString(UTF8_TO_TCHAR(u8"\U0001F4FA")), RandomTimer);
			break;

		case EPatoNeed::Energy:
			SpawnPatocon(FText::FromString(UTF8_TO_TCHAR(u8"\U0001F6CF")), RandomTimer);
			break;

		case EPatoNeed::Hunger:
			SpawnPatocon(FText::FromString(UTF8_TO_TCHAR(u8"\U0001F35E")), RandomTimer);
			break;

		case EPatoNeed::Social:
			SpawnPatocon(FText::FromString(UTF8_TO_TCHAR(u8"\U0001F425")), RandomTimer);
			break;

		default:
			break;
	}
}

void UPatoNeeds::SpawnPatocon(FText Text, float Time)
{
	if (!IsValid(GetOwner()) || !PatoconWidgetClass)
		return;

	if (IsValid(PatoconComponent))
	{
		UPatocon* PatoconWidget = Cast<UPatocon>(PatoconComponent->GetUserWidgetObject());

		if (IsValid(PatoconWidget))
			PatoconWidget->UpdateText(Text);

		PatoconComponent->SetHiddenInGame(false);
		PatoconVisible = true;
		PatoconTimer = Time;

		return;
	}

	PatoconComponent = NewObject<UWidgetComponent>(GetOwner());

	PatoconComponent->SetupAttachment(GetOwner()->GetRootComponent());
	PatoconComponent->SetWidgetClass(PatoconWidgetClass);
	PatoconComponent->SetWidgetSpace(EWidgetSpace::World);
	PatoconComponent->SetDrawSize(FVector2D(120.0f, 120.f));
	PatoconComponent->SetRelativeScale3D(FVector(0.25f));

	PatoconComponent->SetRelativeLocation(FVector(0.f, 0.f, 100.f));

	PatoconComponent->SetAbsolute(false, true, false);
	PatoconComponent->SetWorldRotation(FRotator(0.f, -90.f, 0.f));

	PatoconComponent->RegisterComponent();

	UPatocon* PatoconWidget = Cast<UPatocon>(PatoconComponent->GetUserWidgetObject());

	if (IsValid(PatoconWidget))
		PatoconWidget->UpdateText(Text);
	
	PatoconComponent->SetHiddenInGame(false);
	PatoconVisible = true;
	PatoconTimer = Time;
}