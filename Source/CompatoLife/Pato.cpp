// Fill out your copyright notice in the Description page of Project Settings.


#include "Pato.h"

#include "Block.h"
#include "WaypointComponent.h"
#include "ItemDefinition.h"
#include "Inventory.h"
#include "LevelManager.h"
#include "PatoManager.h"
#include "Interaction.h"

#include "Kismet/GameplayStatics.h"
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

	ResetInteractionTimer();
	SetReadyToInteract(false);
}

// Called every frame
void APato::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	CurrentVelocity = 0.0f;
	CurrentLocation = Root->GetRelativeLocation();

	if (InteractionTimer > 0.0f)
	{
		InteractionTimer -= DeltaTime;
	}

	switch (CurrentState)
	{
		case EPatoState::PAUSED:
			break;

		case EPatoState::SPAWNED:
			break;

		case EPatoState::DRAGGING:
			break;

		case EPatoState::IDLE:

			if (TimeTillInteraction <= 0 && NeighbourPatos.IsEmpty())
			{
				//ADD UPSET / DISCONTENT CALCULATIONS HERE 
				//FOR PATO NOT ABLE TO INTERACT AFTER BEING
				//ALONE ON SEVERAL ATTEMPTS

				ResetInteractionTimer();
			}
			else
			{
				TimeTillInteraction -= DeltaTime;
				Wander(DeltaTime, true);
			}
			break;

			//if (TimeTillInteraction <= 0 && !NeighbourPatos.IsEmpty())
			//{
			//	TargetPato = SetupInteraction(NeighbourPatos);

			//	if (!IsValid(TargetPato))
			//	{
			//		UE_LOG(LogTemp, Error, TEXT("No valid interaction target"));
			//		return;
			//	}
			//	if (!IsValid(PatoManager))
			//	{
			//		UE_LOG(LogTemp, Error, TEXT("Pato has no reference to Pato Manager"));
			//		return;
			//	}

			//	//Set this Pato's target block to the interaction target's Block
			//	TargetBlock = TargetPato->Home;

			//	//Try to get an interaction from the interaction library
			//	TargetInteraction = PatoManager->GetInteraction(this, TargetPato, TargetBlock);

			//	if (!IsValid(TargetInteraction))
			//	{
			//		UE_LOG(LogTemp, Error, TEXT("Couldn't find Target Interaction"));
			//		return;
			//	}

			//	//Update the target Pato's interaction, interaction targer and target waypoint then set them into Interaction Target state
			//	TargetPato->SetPatoState(EPatoState::INTERACTION_TARGET);
			//	TargetPato->SetInteraction(TargetInteraction);
			//	TargetPato->SetTargetPato(this);
			//	TargetPato->SetTargetWaypoint(TargetBlock->GetWaypointOfType(TargetInteraction->WaypointType));

			//	FString TempString = TargetPato->GetTargetWaypoint()->GetName();

			//	UE_LOG(LogTemp, Warning, TEXT("Interaction Target: %s"), *TempString);

			//	//Update this pato's state to moving room in prep to move to the target's room
			//	SetPatoState(EPatoState::MOVING_ROOM);
			//}
			//else if (TimeTillInteraction <= 0 && NeighbourPatos.IsEmpty())
			//{

			//	//ADD UPSET / DISCONTENT CALCULATIONS HERE 
			//	//FOR PATO NOT ABLE TO INTERACT AFTER BEING
			//	//ALONE ON SEVERAL ATTEMPTS

			//	ResetInteractionTimer();
			//}
			//else
			//{
			//	TimeTillInteraction -= DeltaTime;
			//	Wander(DeltaTime);
			//}

		case EPatoState::RETURN_HOME:
			ChangeRoom(DeltaTime, TargetBlock);
			break;
		
		case EPatoState::INTERACTING:
			//Wander(DeltaTime);
			if ((TargetWaypoint->GetWaypointType() != TargetInteraction->WaypointType) && (TargetInteraction->WaypointType != EWaypointType::ANY))
			{
				SetTargetWaypoint(CurrentBlock->GetWaypointOfType(TargetInteraction->WaypointType));
			}


			if (CurrentWaypoint != TargetWaypoint)
			{
				if (WaypointPath.IsEmpty())
				{
					CurrentBlock->GetWaypointPath(CurrentWaypoint, TargetWaypoint);
				}
				//UE_LOG(LogTemp, Warning, TEXT("Moving to Target Waypoint"));
				//Update to get Interaction position from Target Interaction

				MoveToWaypoint(DeltaTime);
				return;
			}

			//UE_LOG(LogTemp, Warning, TEXT("Waiting for Interaction target to reach block"));


			if (TargetPato->GetCurrentWaypoint() == TargetWaypoint && !ReadyToInteract)
			{
				if (!RotateToFace(TargetPato->GetCurrentLocation(), DeltaTime))
				{
					return;
					UE_LOG(LogTemp, Warning, TEXT("Turning to face target"));
				}

				SetReadyToInteract(true);
				return;
			}

			if(TargetPato->GetReadyToInteract() && GetReadyToInteract())
			{
				UE_LOG(LogTemp, Warning, TEXT("Running Interaction"));
				RunInteraction(TargetInteraction->ReceivingInteractionAnimation);
			}
			EndInteraction(true);
			break;

		/*case EPatoState::INTERACTING:
			if (TargetPato->GetCurrentWaypoint() == TargetWaypoint && !ReadyToInteract)
			{
				if (!RotateToFace(TargetPato->GetCurrentLocation(), DeltaTime))
				{
					return;
				}

				SetReadyToInteract(true);
				return;
			}
			if (TargetPato->GetReadyToInteract() && GetReadyToInteract())
			{
				RunInteraction(TargetInteraction->InteractionAnimation);
			}
			EndInteraction(false);

			//===============================================================================================
			if (InteractionTimer > 0.0f)
			{
				InteractionTimer -= DeltaTime;
			}
			else
			{
				
				//==================================================================
				GetGameInstance()->GetSubsystem<ULevelManager>()->AddCash(5);
				//==================================================================
				
				if (GEngine)
				{
					const FString PatoName = GetActorLabel();
					const FString TargetName = IsValid(TargetPato) ? TargetPato->GetActorLabel() : TEXT("INVALID TARGET");

					GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT("%s interacted with: %s"), *PatoName, *TargetName));
				}
				TargetPato = nullptr;
				TargetBlock = Home;
				CurrentState = EPatoState::MOVING_ROOM;
				ResetInteractionTimer();
			}
			break;*/
		case EPatoState::SELECTED:
			break;

		case EPatoState::MINIGAME:
			break;
	}


	
}

void APato::Init()
{
	ResetInteractionTimer();
}

void APato::SetPatoManager(APatoManager* Manager)
{
	if (!IsValid(Manager))
	{
		UE_LOG(LogTemp, Error, TEXT("Attempted to set invalid pato manager reference"));
		return;
	}
	PatoManager = Manager;
}

USkeletalMeshComponent* APato::GetPatoMesh() const
{
	return PatoMesh;
}

FST_PatoStats APato::GetPatoStats() const
{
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
	if (!IsValid(OtherPato) || OtherPato == this)
	{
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
	//Return a value from 0 - 1 on how similar the 2 traits are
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
	//For complimentary traits multiply them together over 200 to get a value from 0 - 1 for how complimentary the Patos are
	return ((PatoATraitA * PatoBTraitB) + (PatoATraitB * PatoBTraitA))/200;
}

void APato::FindNeighbours()
{
	if (Home == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Pato has no reference to a Home block!"));
		return;
	}

	//Get the Pato's Neighbouring blocks from their block
	TArray<ABlock*> BlockNeighbours = Home->GetNeighbours();

	//Clear the list of neighbours the Pato has
	NeighbourPatos.Empty();

	//Run through each of the block's neighbours
	for (ABlock* Block : BlockNeighbours)
	{
		if (!IsValid(Block))
		{
			continue;
		}

		//Try to get the Pato in each neighbouring block
		APato* Pato = Block->GetPato();
		if (IsValid(Pato) && Pato != this)
		{
			//Add the Pato to this Pato's neighbours
			NeighbourPatos.Add(Pato);
		}
	}
}

TArray<APato*> APato::GetNeighbours() const
{
	return NeighbourPatos;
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
		if (Pato->GetPatoState() == EPatoState::IDLE)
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
	APato* Target;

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
				Target = AvailablePatos[AvailablePatos.Num() - i - 1];

				//return the target pato
				return Target;
			}
			else if(AvailablePatos[i]->GetPatoState() == EPatoState::IDLE)
			{
				//Set the target pato to the current pato
				Target = AvailablePatos[i];

				//return the target pato
				return Target;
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
			UpdatePatoChemistry(Pato,0);
			
			Pato->SetPatoCompatibility(this, Compatibility);
			Pato->UpdatePatoChemistry(this, 0);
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

void APato::SetTargetLocation(FVector Target)
{
	TargetLocation = Target;
}

void APato::MovePato(float DeltaTime, FVector Target)
{
	FVector Direction = (Target - CurrentLocation).GetSafeNormal();
	FRotator TargetRotation = ((Target - CurrentLocation).GetSafeNormal()).Rotation();

	FRotator NewRot = FMath::RInterpTo(Root->GetRelativeRotation(), TargetRotation, DeltaTime, 5.0f);
	FVector NewPos = FMath::VInterpConstantTo(CurrentLocation, Target, DeltaTime, MoveSpeed);
	SetActorRelativeRotation(NewRot);
	SetActorRelativeLocation(NewPos);
	
	if (DeltaTime > 0.0f)
	{
		CurrentVelocity = FVector::Dist2D(CurrentLocation, NewPos) / DeltaTime;
	}
	
}

void APato::MoveToWaypoint(float DeltaTime)
{
	if (!IsValid(CurrentBlock))
	{
		return;
	}
	if (FVector::Distance(CurrentLocation, TargetLocation) > ThresholdDistance)
	{
		MovePato(DeltaTime, TargetLocation);
	}
	else
	{
		if (!WaypointPath.IsEmpty())
		{
			CurrentWaypoint = WaypointPath[0];
			WaypointPath.RemoveAt(0);

			if (WaypointPath.IsEmpty())
			{
				return;
			}

			UWaypointComponent* NextWaypoint = WaypointPath[0];

			if (!IsValid(NextWaypoint))
			{
				UE_LOG(LogTemp, Error, TEXT("Invalid next waypoint"));
				WaypointPath.Empty();
				return;
			}

			if (TargetWaypoint == NextWaypoint)
			{
				if (CurrentBlock == Home)
				{
					TargetLocation = CurrentBlock->GetRandomWaypointPosition(NextWaypoint);
				}
				else if(TargetBlock != Home)
				{
					//Get Interaction position if we are not in our home block
					TargetLocation = CurrentBlock->GetWaypointPosition(TargetWaypoint, TargetInteraction->InteractionOffset);
				}
			}
			else
			{
				TargetLocation = CurrentBlock->GetRandomWaypointInnerPosition(NextWaypoint);
			}
		}
	}
}

void APato::Wander(float DeltaTime, bool UseWanderWaitTimer)
{
	if (!IsValid(CurrentBlock) || !IsValid(CurrentWaypoint))
	{
		return;
	}

	if (WanderWaitTimer > 0.0f && UseWanderWaitTimer)
	{
		WanderWaitTimer -= DeltaTime;
		return;
	}

	if (CurrentWaypoint != TargetWaypoint)
	{
		if (WaypointPath.IsEmpty())
		{
			UE_LOG(LogTemp, Warning, TEXT("Pato has no route to target waypoint"));
			TargetWaypoint = CurrentWaypoint;
			return;
		}

		MoveToWaypoint(DeltaTime);
	}
	else
	{
		if (UseWanderWaitTimer)
		{
			WanderWaitTimer = FMath::FRandRange(MinWanderWaitTime, MaxWanderWaitTime);
		}

		SetTargetWaypoint(CurrentBlock->GetRandomWaypoint(CurrentWaypoint));
		if (!IsValid(TargetWaypoint) || TargetWaypoint == CurrentWaypoint)
		{
			return;
		}

		WaypointPath = CurrentBlock->GetWaypointPath(CurrentWaypoint, TargetWaypoint);
		if (WaypointPath.IsEmpty())
		{
			UE_LOG(LogTemp, Warning, TEXT("No path between selected waypoints"));
			TargetWaypoint = CurrentWaypoint;
			return;
		}

		if (TargetWaypoint == WaypointPath[0])
		{
			TargetLocation = CurrentBlock->GetRandomWaypointPosition(WaypointPath[0]);
		}
		else
		{
			TargetLocation = CurrentBlock->GetRandomWaypointInnerPosition(WaypointPath[0]);
		}
		//TargetLocation = GetWanderTarget();
	}
}

float APato::GetCurrentVelocity() const
{
	return CurrentVelocity;
}

void APato::ChangeRoom(float DeltaTime, ABlock* TargetRoom)
{
	if (!IsValid(TargetRoom))
	{
		return;
	}
	UWaypointComponent* Door;

	if (CurrentBlock != TargetRoom)
	{
		Door = CurrentBlock->GetDoorWaypoint();
		if (TargetWaypoint != Door)
		{
			SetTargetWaypoint(Door);
		}

		if (CurrentWaypoint != TargetWaypoint)
		{
			MoveToWaypoint(DeltaTime);
		}
		else
		{
			MoveToBlock(TargetBlock);

			if (IsValid(TargetPato) && CurrentBlock != Home)
			{
				SetTargetWaypoint(TargetPato->GetTargetWaypoint());
			}
			else if (CurrentBlock == Home)
			{
				CurrentState = EPatoState::IDLE;
				return;
			}
		}
	}
	else //If we are in the target room
	{
		if (CurrentWaypoint != TargetWaypoint)
		{
			MoveToWaypoint(DeltaTime);
		}
		else
		{
			if (CurrentBlock == Home)
			{
				CurrentState = EPatoState::IDLE;
				TargetBlock = nullptr;
				return;
			}
			if (IsValid(TargetPato))
			{
				CurrentState = EPatoState::INTERACTING;
				/*if (TargetPato->CurrentWaypoint == TargetPato->TargetWaypoint)
				{
					CurrentState = EPatoState::INTERACTING;
					InteractionTimer = 5.0f;
					TargetPato->SetPatoState(EPatoState::INTERACTING);
					TargetPato->InteractionTimer = 5.0f;
				}*/
			}
		}
	}

	/*if (FVector::Distance(CurrentLocation, CurrentBlock->GetExitPosition()) > ThresholdDistance) 
	{
		MovePato(DeltaTime, CurrentBlock->GetExitPosition());
	}
	else
	{
		MoveToBlock(TargetBlock);
	}*/
	
	/*if(TargetBlock == CurrentBlock)
	{
		if (FVector::Distance(CurrentLocation, FVector(0.0f, 0.0f, 16.6f)) > ThresholdDistance)
		{
			MovePato(DeltaTime, FVector(0.0f, 0.0f, 16.6f));
		}
		else
		{
			if (TargetBlock == Home)
			{
				CurrentState = EPatoState::IDLE;
			}
			else if(!(FVector::Distance(TargetPato->Root->GetRelativeLocation(), TargetPato->TargetLocation) > ThresholdDistance))
			{
				CurrentState = EPatoState::INTERACTING;
				InteractionTimer = 5.0f;
				TargetPato->SetPatoState(EPatoState::INTERACTING);
				TargetPato->InteractionTimer = 5.0f;
			}
		}
	}*/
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

	CurrentWaypoint = Home->GetDoorWaypoint();
	if (!IsValid(CurrentWaypoint))
	{
		UE_LOG(LogTemp, Error, TEXT("No door waypoint found!"));
		return;
	}

	SetActorRelativeLocation(Home->GetActorTransform().InverseTransformPosition(CurrentWaypoint->GetComponentLocation()));

	SetTargetWaypoint(Home->GetRandomWaypoint());
	if (!IsValid(TargetWaypoint))
	{
		UE_LOG(LogTemp, Error, TEXT("No valid target waypoint found!"));
		return;
	}

	WaypointPath = Home->GetWaypointPath(CurrentWaypoint, TargetWaypoint);
	if (WaypointPath.IsEmpty())
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to generate initial waypoint path!"));
		return;
	}

	if (TargetWaypoint == WaypointPath[0])
	{
		TargetLocation = Home->GetRandomWaypointPosition(WaypointPath[0]);
	}
	else
	{
		TargetLocation = Home->GetRandomWaypointInnerPosition(WaypointPath[0]);
	}
	//TargetLocation = GetWanderTarget();

	UE_LOG(LogTemp, Warning, TEXT("Pato initialized with %d waypoints"), WaypointPath.Num());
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

	UWaypointComponent* Door = CurrentBlock->GetDoorWaypoint();

	if (!IsValid(Door))
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid door waypoint"));
		return;
	}

	SetActorRelativeLocation(Door->GetRelativeLocation());
	//SetActorRotation(FRotator(0.0f, 0.0f, 0.0f));

	CurrentWaypoint = CurrentBlock->GetDoorWaypoint();
	SetTargetWaypoint(CurrentBlock->GetRandomWaypoint(CurrentWaypoint));

	if (WaypointPath.IsEmpty())
	{
		UE_LOG(LogTemp, Error, TEXT("No waypoint path after changing blocks!"));
		TargetWaypoint = CurrentWaypoint;
	}

	if (TargetWaypoint == WaypointPath[0])
	{
		TargetLocation = CurrentBlock->GetRandomWaypointPosition(WaypointPath[0]);
	}
	else
	{
		TargetLocation = CurrentBlock->GetRandomWaypointInnerPosition(WaypointPath[0]);
	}
}

void APato::ReceiveItem(UItemDefinition* Item)
{
	//Check the item passed in is a valid item definition
	if (!IsValid(Item))
	{
		//Throw an error if it is not
		UE_LOG(LogTemp, Error, TEXT("Item reference is not valid"));
		return;
	}
	
	//Create a pointer for a temporary item definition for swaping items out
	UItemDefinition* TempItem = nullptr;

	//Get the items type and run the assignment/swap according to the item type
	//switch (Item->ItemType)
	//{
	//	case EItemType::Head:
	//		//If the slot is already occupied
	//		if (IsValid(HeadSlot))
	//		{
	//			//Assign the item in the slot to the temporary pointer
	//			TempItem = HeadSlot;
	//		}
	//		//Update the item slot with the input item
	//		HeadSlot = Item;
	//		break;

	//	case EItemType::Torso:
	//		//If the slot is already occupied
	//		if (IsValid(TorsoSlot))
	//		{
	//			//Assign the item in the slot to the temporary pointer
	//			TempItem = TorsoSlot;
	//		}
	//		//Update the item slot with the input item
	//		TorsoSlot = Item;
	//		break;

	//	case EItemType::Legs:
	//		//If the slot is already occupied
	//		if (IsValid(LegSlot))
	//		{
	//			//Assign the item in the slot to the temporary pointer
	//			TempItem = LegSlot;
	//		}
	//		//Update the item slot with the input item
	//		LegSlot = Item;
	//		break;
	//}

	//Check if we have a reference to the inventory
	if (!IsValid(InventoryReference))
	{
		//Get a reference to the Player Pawn 
		APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

		//If we can't get a reference to the Player Pawn throw an error
		if (!IsValid(PlayerPawn))
		{
			UE_LOG(LogTemp, Error, TEXT("Couldn't find Player Pawn when Pato received item"));
			return;
		}

		//Get a reference to the Inventory from the Player Pawn
		InventoryReference = PlayerPawn->FindComponentByClass<UInventory>();

		//If we can't get a reference to the Inventory throw an error
		if (!IsValid(InventoryReference))
		{
			UE_LOG(LogTemp, Error, TEXT("Couldn't get reference to Inventory when Pato received item"));
			return;
		}
	}

	//If the Pato already had an item
	if (IsValid(TempItem))
	{
		//Add the item back into the inventory
		InventoryReference->AddToInventory(TempItem);
	}
	//Remove the item added to the Pato from the inventory
	InventoryReference->RemoveFromInventory(Item);
}

TArray<UItemDefinition*> APato::GetEquippedItems() const
{
	TArray< UItemDefinition*> Items = {};

	if (IsValid(HeadSlot))
	{
		Items.AddUnique(HeadSlot);
	}
	if (IsValid(TorsoSlot))
	{
		Items.AddUnique(TorsoSlot);
	}
	if (IsValid(LegSlot))
	{
		Items.AddUnique(LegSlot);
	}

	return Items;
}

UWaypointComponent* APato::GetCurrentWaypoint() const
{
	return CurrentWaypoint;
}

void APato::SetCurrentWaypoint(UWaypointComponent* Waypoint)
{
	CurrentWaypoint = Waypoint;
}

UWaypointComponent* APato::GetTargetWaypoint() const
{
	return TargetWaypoint;
}

void APato::SetTargetWaypoint(UWaypointComponent* Waypoint)
{
	if (!IsValid(Waypoint))
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid target waypoint"));
		return;
	}
	TargetWaypoint = Waypoint;
	WaypointPath = CurrentBlock->GetWaypointPath(CurrentWaypoint, TargetWaypoint);
}

bool APato::RotateToFace(const FVector& Target, float DeltaTime)
{
	FRotator TargetRotation = ((Target - CurrentLocation).GetSafeNormal()).Rotation();

	float YawDifference = FMath::FindDeltaAngleDegrees(Root->GetRelativeRotation().Yaw, TargetRotation.Yaw);

	if (FMath::Abs(YawDifference) > ThresholdDistance)
	{
		FRotator NewRot = FMath::RInterpTo(Root->GetRelativeRotation(), TargetRotation, DeltaTime, 5.0f);
		SetActorRelativeRotation(NewRot);
		return false;
	}

	return true;
}

void APato::SetInteraction(UInteraction* Interaction)
{
	if (!IsValid(Interaction))
	{
		UE_LOG(LogTemp, Error, TEXT("Attempted to set interaction to invalid interaction"));
		return;
	}
	TargetInteraction = Interaction;
}

void APato::SetTargetPato(APato* Target)
{
	if (!IsValid(Target))
	{
		UE_LOG(LogTemp, Error, TEXT("Target Pato is not valid"));
		return;
	}
	TargetPato = Target;
}

APato* APato::GetTargetPato() const
{
	return TargetPato;
}

FVector APato::GetCurrentLocation() const
{
	return CurrentLocation;
}

void APato::SetReadyToInteract(bool Ready)
{
	ReadyToInteract = Ready;
}

bool APato::GetReadyToInteract() const
{
	return ReadyToInteract;
}

void APato::RunInteraction(UAnimSequenceBase* Animation)
{
	if (!IsValid(Animation))
	{
		UE_LOG(LogTemp, Error, TEXT("Interaction has no valid animation"));
		return;
	}

	//Check the Animation mode is blueprint and the interaction timer is 0 or lower
	if (PatoMesh->GetAnimationMode() == EAnimationMode::AnimationBlueprint && InteractionTimer  <=  0)
	{
		UE_LOG(LogTemp, Error, TEXT("Running Single Animation"));
		//Set animation mode to single node and play the animation once
		PatoMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
		PatoMesh->PlayAnimation(Animation, false);

		//Set the interaction timer to the animation length
		InteractionTimer = Animation->GetPlayLength();
		return;
	}
}

void APato::EndInteraction(bool IsTarget)
{
	if (PatoMesh->GetAnimationMode() == EAnimationMode::AnimationSingleNode && InteractionTimer <= 0)
	{
		UE_LOG(LogTemp, Error, TEXT("Returning to animation blueprint"));
		//Set the Animation back to the blueprint
		PatoMesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
		UpdatePatoChemistry(TargetPato, TargetInteraction->ChemistryGain);
		ResetInteractionTimer();
		SetReadyToInteract(false);
		TargetPato = nullptr;


		if (IsTarget)
		{
			UE_LOG(LogTemp, Error, TEXT("Returning to Idle"));
			SetPatoState(EPatoState::IDLE);
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Returning to Room"));
			GetGameInstance()->GetSubsystem<ULevelManager>()->AddCash(TargetInteraction->CashAmtGain);
			TargetBlock = Home;
			SetPatoState(EPatoState::MOVING_ROOM);
		}
		TargetInteraction = nullptr;
	}
}

// Called to bind functionality to input
/*
void APato::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}*/

