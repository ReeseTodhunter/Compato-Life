// Fill out your copyright notice in the Description page of Project Settings.


#include "Pato.h"

#include "Block.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"

// Sets default values
APato::APato()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Setup the scene root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	//Setup the Pato's Mesh component
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh -> SetupAttachment(Root);

	//Setup the Pato's collider
	HitBox = CreateDefaultSubobject<UCapsuleComponent>(TEXT("HitBox"));
	HitBox -> SetupAttachment(Root);
}

// Called when the game starts or when spawned
void APato::BeginPlay()
{
	Super::BeginPlay();

	CurrentState = EPatoState::IDLE;

	/*
	UE_LOG(LogTemp, Log, TEXT("%s Charisma: %d"), *GetActorLabel(), PatoTraits.Charisma);
	UE_LOG(LogTemp, Log, TEXT("%s Creativity: %d"), *GetActorLabel(), PatoTraits.Creativity);
	UE_LOG(LogTemp, Log, TEXT("%s Intelligence: %d"), *GetActorLabel(), PatoTraits.Intelligence);
	UE_LOG(LogTemp, Log, TEXT("%s Dexterity: %d"), *GetActorLabel(), PatoTraits.Dexterity);
	UE_LOG(LogTemp, Log, TEXT("%s Resilience: %d"), *GetActorLabel(), PatoTraits.Resilience);
	*/
	if (!NeighbourPatos.IsEmpty())
	{
		for (APato* Pato : NeighbourPatos)
		{
			if (IsValid(Pato))
			{
				int32 tempCompatibility = CalculateCompatibilityWithPato(Pato);
				UE_LOG(LogTemp, Log, TEXT("%s Compatibility with %s: %d"), *GetActorLabel(), *Pato->GetActorLabel(), tempCompatibility);
			}
		}
	}
	//Remove once init is setup properly
	ResetInteractionTimer();
}

// Called every frame
void APato::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	switch (CurrentState)
	{
		case EPatoState::PAUSED:
			break;

		case EPatoState::IDLE:

			if (TimeTillInteraction <= 0 && !NeighbourPatos.IsEmpty())
			{
				InteractionTarget = SetupInteraction(NeighbourPatos);
			}
			else
			{
				TimeTillInteraction -= DeltaTime;
			}
			break;

		case EPatoState::MOVING_ROOM:
			break;
		
		case EPatoState::INTERACTION_TARGET:
			break;

		case EPatoState::INTERACTING:
			break;
	}


	
}

void APato::Init(ABlock* Block)
{
	//Check if the block reference is a valid reference
	if (!IsValid(Block)) 
	{
		//If not exit the initalisation early and log an error
		UE_LOG(LogTemp, Error, TEXT("Bad initialisation block reference invalid"));
		return;
	}
	//If having a valid reference setup the block reference
	Home = Block;

	ResetInteractionTimer();
}

FST_PatoStats APato::GetPatoStats() const
{
	//Getter for the Pato traits structure
	return PatoTraits;
}

EPatoState APato::GetPatoState() const
{
	return CurrentState;
}

void APato::SetPatoCompatibility(APato* Pato, const int32 Compatibility)
{
	PatoTraits.Compatibility.Add(Pato, Compatibility);
}

void APato::UpdatePatoChemistry(APato* Pato, const int32 ChemistryGain)
{
	if (PatoTraits.Chemistry.Contains(Pato))
	{
		PatoTraits.Chemistry[Pato] += ChemistryGain;
	}
	else
	{
		PatoTraits.Chemistry.Add(Pato, ChemistryGain);
	}
}

int32 APato::CalculateCompatibilityWithPato(const APato* OtherPato) const
{
	//Check the reference to the other Pato is valid
	if (!IsValid(OtherPato) || OtherPato == this)
	{
		//If not valid return early and log an error
		UE_LOG(LogTemp, Error, TEXT("Invalid reference to Pato in Compatibility Calculation"));
		return 0;
	}
	
	float Similarity = GetSimilarityScoreWithPato(OtherPato->GetPatoStats());
	float Complimentary = GetComplimentaryScoreWithPato(OtherPato->GetPatoStats());

	float RawCompatibility = (Similarity * 0.6) + (Complimentary * 0.4);

	float Compatibility = ((RawCompatibility - 0.5f) * 2.5f) + 0.5f;
	Compatibility = FMath::Clamp(Compatibility, 0.0f, 1.0f);

	return FMath::RoundToInt32(Compatibility * 100);
}

float APato::GetSimilarityScoreWithPato(const FST_PatoStats& OtherPatoStats) const
{
	float tempSimilarity = GetTraitSimilarityScore(PatoTraits.Charisma, OtherPatoStats.Charisma);
	tempSimilarity += GetTraitSimilarityScore(PatoTraits.Creativity, OtherPatoStats.Creativity);
	tempSimilarity += GetTraitSimilarityScore(PatoTraits.Intelligence, OtherPatoStats.Intelligence);
	tempSimilarity += GetTraitSimilarityScore(PatoTraits.Dexterity, OtherPatoStats.Dexterity);
	tempSimilarity += GetTraitSimilarityScore(PatoTraits.Resilience, OtherPatoStats.Resilience);

	return tempSimilarity / 5;
}

float APato::GetTraitSimilarityScore(const int32 TraitA, const int32 TraitB) const
{
	//Return a value between 0 and 1 of how close the 2 traits are
	return 1 - ((abs(TraitA - TraitB)) / 10);
}

float APato::GetComplimentaryScoreWithPato(const FST_PatoStats& OtherPatoStats) const
{
	float tempComplimentary = GetTraitComplimentaryScore(PatoTraits.Charisma, PatoTraits.Creativity, OtherPatoStats.Charisma, OtherPatoStats.Creativity);
	tempComplimentary += GetTraitComplimentaryScore(PatoTraits.Charisma, PatoTraits.Intelligence, OtherPatoStats.Charisma, OtherPatoStats.Intelligence);
	tempComplimentary += GetTraitComplimentaryScore(PatoTraits.Creativity, PatoTraits.Dexterity, OtherPatoStats.Creativity, OtherPatoStats.Dexterity);
	tempComplimentary += GetTraitComplimentaryScore(PatoTraits.Dexterity, PatoTraits.Resilience, OtherPatoStats.Dexterity, OtherPatoStats.Resilience);
	tempComplimentary += GetTraitComplimentaryScore(PatoTraits.Intelligence, PatoTraits.Resilience, OtherPatoStats.Intelligence, OtherPatoStats.Resilience);
	
	return tempComplimentary / 5;
}

float APato::GetTraitComplimentaryScore(const int32 PatoATraitA, const int32 PatoATraitB, const int32 PatoBTraitA, const int32 PatoBTraitB) const
{
	return ((PatoATraitA * PatoBTraitB) + (PatoATraitB * PatoBTraitA))/200;
}

void APato::ResetInteractionTimer()
{
	TimeTillInteraction = FMath::FRandRange(MinTimeTillInteraction, MaxTimeTillInteraction);
}

TMap<APato*, int32> APato::SetupInteraction(const TArray<APato*> Patos)
{
	if (Patos.IsEmpty())
	{
		ResetInteractionTimer();
		return TMap<APato*, int32>{};
	}

	TArray<APato*> AvailablePatos;

	for (APato* Pato : Patos)
	{
		if (Pato->GetPatoState() != EPatoState::INTERACTING)
		{
			AvailablePatos.Add(Pato);
		}
	}

	if (AvailablePatos.IsEmpty())
	{
		ResetInteractionTimer();
		return TMap<APato*, int32>{};
	}

	CheckCompatibilities(Patos);

	AvailablePatos = SortPatosByCompatibility(AvailablePatos);

	return TMap<APato*, int32>{};
}

void APato::CheckCompatibilities(const TArray<APato*> Patos)
{
	for (APato* Pato : Patos)
	{
		if (!PatoTraits.Compatibility.Contains(Pato))
		{
			int32 Compatibility = CalculateCompatibilityWithPato(Pato);

			SetPatoCompatibility(Pato, Compatibility);
			
			Pato->SetPatoCompatibility(this, Compatibility);
		}
	}
}

TArray<APato*> APato::SortPatosByCompatibility(const TArray<APato*> Patos) const
{
	return TArray<APato*>{};
}
// Called to bind functionality to input
/*
void APato::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}*/

