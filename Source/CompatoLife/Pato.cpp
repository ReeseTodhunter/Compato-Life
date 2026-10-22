// Fill out your copyright notice in the Description page of Project Settings.


#include "Pato.h"

#include "Block.h"
#include "LevelManager.h"
#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"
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
	PatoMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("PatoMesh"));
	PatoMesh-> SetupAttachment(Root);

	//Setup the Pato's collider
	HitBox = CreateDefaultSubobject<UCapsuleComponent>(TEXT("HitBox"));
	HitBox -> SetupAttachment(Root);
}

// Called when the game starts or when spawned
void APato::BeginPlay()
{
	Super::BeginPlay();

	TargetLocation = GetWanderTarget();
	ResetInteractionTimer();
	CurrentState = EPatoState::IDLE;
}

// Called every frame
void APato::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	CurrentVelocity = 0.0f;

	switch (CurrentState)
	{
		case EPatoState::PAUSED:
			break;

		case EPatoState::IDLE:

			if (TimeTillInteraction <= 0 && !NeighbourPatos.IsEmpty())
			{
				InteractionTarget = SetupInteraction(NeighbourPatos);
			}
			else if (TimeTillInteraction <= 0 && NeighbourPatos.IsEmpty())
			{
				ResetInteractionTimer();
			}
			else
			{
				TimeTillInteraction -= DeltaTime;
				Wander(DeltaTime, TargetLocation);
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

void APato::Init()
{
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

void APato::SetPatoState(const EPatoState State)
{
	CurrentState = State;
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

TArray<APato*> APato::FindNeighbours() const
{
	if (Home == nullptr)
	{
		return TArray<APato*>{};
	}

	TArray<ABlock*> BlockNeighbours = Home->GetNeighbours();
	TArray<APato*> PatoNeighbours;

	for (ABlock* Block : BlockNeighbours)
	{
		APato* Pato = Block->GetPato();
		if (Pato != nullptr)
		{
			PatoNeighbours.Add(Pato);
		}
	}

	return PatoNeighbours;
}

void APato::ResetInteractionTimer()
{
	TimeTillInteraction = FMath::FRandRange(MinTimeTillInteraction, MaxTimeTillInteraction);
}

APato* APato::SetupInteraction(const TArray<APato*> Patos)
{
	//Check the array of patos is not empty
	if (Patos.IsEmpty())
	{
		//If it is empty reset the timer until the next interaction and return
		ResetInteractionTimer();
		return nullptr;
	}

	//Check all pato's Compatibilities
	CheckCompatibilities(Patos);

	//Setup Temporary Array of available patos and the total compatibility of all Patos in the array
	TArray<APato*> AvailablePatos;
	int32 TotalCompatibility = 0;

	//For each pato in the array of patos
	for (APato* Pato : Patos)
	{
		//Check the current pato is valid
		if (!IsValid(Pato) || Pato == this)
		{
			UE_LOG(LogTemp, Error, TEXT("Invalid Pato in Neighbour Patos put into Setup Interaction"));
			continue;
		}

		//If the pato is not interacting
		if (Pato->GetPatoState() != EPatoState::INTERACTING)
		{
			//Add the pato to the array of available patos
			AvailablePatos.Add(Pato);
			//Increment the total compatibility by the pato's compatibility
			TotalCompatibility += PatoTraits.Compatibility[Pato];
		}
	}

	//Check if the available patos array is empty
	if (AvailablePatos.IsEmpty())
	{
		//If it is empty reset the timer until the next interaction and return
		ResetInteractionTimer();
		return nullptr;
	}

	//Sort the available patos by their compatibility
	AvailablePatos = SortPatosByCompatibility(AvailablePatos);

	//Setup temporary variables for randomising which pato we interact with
	int32 HighestOrLowestCompatibilityRoll = FMath::RandRange(0, 99);
	int32 InteractionRandomRoll = FMath::RandRange(0, TotalCompatibility);
	int32 AccumulatedCompatibility = 0;

	//Setup a temporary variable for the target pato
	APato* TargetPato;

	//for each pato in the available patos array
	for (int32 i = 0; i < AvailablePatos.Num(); ++i)
	{
		//Increment the accumulated compatibility by the pato's compatibility
		AccumulatedCompatibility += PatoTraits.Compatibility[AvailablePatos[i]];
		
		//If the accumulated compatibility is greater than the randomly rolled interaction
		if (InteractionRandomRoll <= AccumulatedCompatibility)
		{
			//If the roll for favouring interacting with a low compatibility pato is less than the chance to interact with the low compativility pato and the pato is not interacting
			if ((HighestOrLowestCompatibilityRoll < ChanceToInteractWithLowCompatibility) && (AvailablePatos[AvailablePatos.Num() - i - 1]->GetPatoState() != EPatoState::INTERACTING))
			{
				//Flip the available patos array and set the target pato to the equvailent pato in the flipped array
				TargetPato = AvailablePatos[AvailablePatos.Num() - i - 1];
				//Update the target pato's state to be the interaction target
				TargetPato->SetPatoState(EPatoState::INTERACTION_TARGET);
				//Update this pato's state to moving room in prep to move to the target's room
				SetPatoState(EPatoState::MOVING_ROOM);


				//GetGameInstance()->GetSubsystem<ULevelManager>()->AddSocialScore(1000);


				//return the target pato
				return TargetPato;
			}
			else if(AvailablePatos[i]->GetPatoState() != EPatoState::INTERACTING)
			{
				//Set the target pato to the current pato
				TargetPato = AvailablePatos[i];
				//Update the target pato's state to be the interaction target
				TargetPato->SetPatoState(EPatoState::INTERACTION_TARGET);
				//Update this pato's state to moving room in prep to move to the target's room
				SetPatoState(EPatoState::MOVING_ROOM);


				//GetGameInstance()->GetSubsystem<ULevelManager>()->AddSocialScore(1000);


				//return the target pato
				return TargetPato;
			}
		}
	}

	return nullptr;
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
	//Setup a temporary array of sorted patos
	TArray<APato*> SortedPatos = Patos;

	//Check that there is more than 1 pato in the array to sort
	if (SortedPatos.Num() > 1)
	{
		//Setup bubble sort for loops
		for (int32 i = 0; i < SortedPatos.Num() - 1; ++i)
		{
			for (int32 j = 0; j < SortedPatos.Num() - 1 - i; ++j)
			{
				//if the current pato compatibility and the next 
				if (PatoTraits.Compatibility[SortedPatos[j]] > PatoTraits.Compatibility[SortedPatos[j + 1]])
				{
					APato* TempPato = SortedPatos[j];
					SortedPatos[j] = SortedPatos[j + 1];
					SortedPatos[j + 1] = TempPato;
				}
			}
		}
	}
	
	return SortedPatos;
}

FVector APato::GetWanderTarget()const
{
	if (!IsValid(CurrentBlock))
	{
		UE_LOG(LogTemp, Error, TEXT("Trying to find wander target but no current block"));
		return FVector(0.0f, 0.0f, 0.0f);
	}

	return CurrentBlock->GetRandomPositionInBlock();
}

void APato::Wander(float DeltaTime, FVector Target)
{
	if (!IsValid(CurrentBlock))
	{
		return;
	}

	if (WanderWaitTimer > 0.0f)
	{
		WanderWaitTimer -= DeltaTime;
		return;
	}

	CurrentLocation = Root->GetRelativeLocation();

	if (FVector::Distance(CurrentLocation, Target) > ThresholdDistance)
	{
		FVector Direction = (Target - CurrentLocation).GetSafeNormal();
		FRotator TargetRotation = ((Target - CurrentLocation).GetSafeNormal()).Rotation();
		
		FRotator NewRot = FMath::RInterpTo(Root->GetRelativeRotation(), TargetRotation, DeltaTime, 5.0f);
		FVector NewPos = FMath::VInterpConstantTo(CurrentLocation, Target, DeltaTime, MoveSpeed);
		SetActorRelativeRotation(NewRot);
		SetActorRelativeLocation(NewPos);

		if (DeltaTime > 0.0f)
		{
			CurrentVelocity = FVector::Dist2D(
				CurrentLocation,
				NewPos
			) / DeltaTime;
		}
	}
	else
	{
		TargetLocation = GetWanderTarget();

		WanderWaitTimer = FMath::FRandRange(MinWanderWaitTime, MaxWanderWaitTime);
	}
}

float APato::GetCurrentVelocity() const
{
	return CurrentVelocity;
}

void APato::SetHomeBlock(ABlock* Block)
{
	//Check if the block reference is a valid reference
	if (!IsValid(Block))
	{
		//If not exit the initalisation early and log an error
		UE_LOG(LogTemp, Error, TEXT("Block reference invalid when setting block"));
		return;
	}
	//If having a valid reference setup the block reference
	Home = Block;
	CurrentBlock = Home;

	AttachToActor(Home, FAttachmentTransformRules::KeepRelativeTransform);
	SetActorRelativeLocation(Home->GetExitPosition());
	FindNeighbours();
	TargetLocation = GetWanderTarget();
}

void APato::MoveToBlock(ABlock* Block)
{
	if (!IsValid(Block))
	{
		UE_LOG(LogTemp, Error, TEXT("Block reference invalid when moving block"));
		return;
	}

	CurrentBlock = Block;
	AttachToActor(CurrentBlock, FAttachmentTransformRules::KeepRelativeTransform);
	SetActorRelativeLocation(CurrentBlock->GetExitPosition());
}

// Called to bind functionality to input
/*
void APato::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}*/

