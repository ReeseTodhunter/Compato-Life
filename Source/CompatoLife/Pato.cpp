// Fill out your copyright notice in the Description page of Project Settings.


#include "Pato.h"

#include "Block.h"
#include "WaypointComponent.h"
#include "ItemDefinition.h"
#include "Inventory.h"
#include "LevelManager.h"
#include "PatoManager.h"
#include "Interaction.h"

#include "EnhancedInputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/CapsuleComponent.h"

#include "Engine/EngineTypes.h"
#include "HAL/PlatformTime.h"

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
	PatoMesh->SetupAttachment(Root);

	//Setup the Pato's collider
	HitBox = CreateDefaultSubobject<UCapsuleComponent>(TEXT("HitBox"));
	HitBox->SetupAttachment(Root);
	HitBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	HitBox->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

// Called when the game starts or when spawned
void APato::BeginPlay()
{
	Super::BeginPlay();

	SetReadyToInteract(false);

	PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerController->InputComponent))
	{
		EIC->BindAction(IA_LeftClick, ETriggerEvent::Triggered, this, &APato::StartDragging);
		EIC->BindAction(IA_LeftClick, ETriggerEvent::Completed, this, &APato::StopDragging);
	}
}

// Called every frame
void APato::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	CurrentVelocity = 0.0f;
	CurrentLocation = Root->GetRelativeLocation();

	switch (CurrentState)
	{
#pragma region PAUSED
		case EPatoState::PAUSED:
			break;
#pragma endregion

#pragma region SPAWNED
		case EPatoState::SPAWNED:

			//Move Pato to location in Queue
			MovePato(DeltaTime, TargetLocation);
			//=====================================
			//=========ADD IN QUEUING CODE=========
			//=====================================

			break;
#pragma endregion

#pragma region DRAGGING
		case EPatoState::DRAGGING:

			//=====================================
			//=========ADD IN DRAGGING CODE========
			//=====================================

			break;
#pragma endregion

#pragma region IDLE
		case EPatoState::IDLE:

			//=====================================
			//=====ADD IN ANIMATION SWITCH CODE====
			//=====================================

			//Wander while idle
			Wander(DeltaTime, true);

			//=====================================
			//==========ADD IN NEEDS CODE==========
			//=====================================

			break;
#pragma endregion

#pragma region RETURN_HOME
		case EPatoState::RETURN_HOME:

			//Return to home block
			ReturnHome(DeltaTime);

			break;
#pragma endregion

#pragma region INTERACTING
		case EPatoState::INTERACTING:

			if (!IsValid(TargetInteraction))
			{
				if (CurrentBlock == Home)
				{
					UE_LOG(LogTemp, Error, TEXT("No Interaction found returning to idle"));
					SetPatoState(EPatoState::IDLE);
					return;
				}
				else
				{
					UE_LOG(LogTemp, Error, TEXT("No Interaction found returning home"));
					SetPatoState(EPatoState::RETURN_HOME);
					return;
				}
			}

			//Decrement the interaction timer
			if (InteractionTimer > 0.0f)
			{
				InteractionTimer -= DeltaTime;
			}


			//If the TargetWaypoint Type is not the interaction Waypoint type and the interaction Waypoint type is not ANY
			if ((TargetWaypoint->GetWaypointType() != TargetInteraction->WaypointType) && (TargetInteraction->WaypointType != EWaypointType::ANY))
			{
				//Reset the target waypoint
				SetTargetWaypoint(CurrentBlock->GetWaypointOfType(TargetInteraction->WaypointType));
			}

			//Move to the Target Waypoint
			if (CurrentWaypoint != TargetWaypoint)
			{
				if (WaypointPath.IsEmpty())
				{
					CurrentBlock->GetWaypointPath(CurrentWaypoint, TargetWaypoint);
				}
				MoveToWaypoint(DeltaTime);
				return;
			}
			
			//If the TargetPato has reached the interaction location and this Pato is not yet ready to interact
			if (TargetPato->GetCurrentWaypoint() == TargetWaypoint && !ReadyToInteract)
			{
				//Turn to face the TargetPato
				if (!RotateToFace(TargetPato->GetCurrentLocation(), DeltaTime))
				{
					return;
				}
				SetReadyToInteract(true);
			}

			//If both Patos ready to interact run the interaction
			if (TargetPato->GetReadyToInteract() && GetReadyToInteract())
			{
				UE_LOG(LogTemp, Log, TEXT("Running Interaction"));
				//If in home block run recieve interaction animation
				if (CurrentBlock == Home)
				{
					RunInteraction(TargetInteraction->ReceivingInteractionAnimation);
				}
				//If not in home block run main interaction animation
				else
				{
					RunInteraction(TargetInteraction->InteractionAnimation);
				}
			}

			//Run the end interaction
			EndInteraction();
			break;
#pragma endregion

#pragma region SELECTED
		case EPatoState::SELECTED:
			break;
#pragma endregion

#pragma region MINIGAME
		case EPatoState::MINIGAME:

			//=====================================
			//=====ADD IN ANIMATION SWITCH CODE====
			//=====================================
			
			//Run wander with no pauses
			Wander(DeltaTime, false);

			break;
#pragma endregion	
	}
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

APato* APato::SetupInteraction(const TArray<APato*> Patos)
{
	//Check the array of patos is not empty
	if (Patos.IsEmpty())
	{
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
	//If not within the threshold range of the target position move towards the target
	if (FVector::Distance(CurrentLocation, TargetLocation) > ThresholdDistance)
	{
		MovePato(DeltaTime, TargetLocation);
	}
	else
	{	//If the waypoint path is not empty update our current waypoint and remove it from the waypoint path
		if (!WaypointPath.IsEmpty())
		{
			CurrentWaypoint = WaypointPath[0];
			WaypointPath.RemoveAt(0);

			//If the waypoint path is now empty return
			if (WaypointPath.IsEmpty())
			{
				return;
			}

			//Check the next waypoint is vaild
			UWaypointComponent* NextWaypoint = WaypointPath[0];
			if (!IsValid(NextWaypoint))
			{
				UE_LOG(LogTemp, Error, TEXT("Invalid next waypoint"));
				WaypointPath.Empty();
				return;
			}

			//If the next waypoint is the target waypoint
			if (TargetWaypoint == NextWaypoint)
			{
				//If the pato has an interaction get the position to interact based on the offset on the interaction
				if (IsValid(TargetInteraction))
				{
					if (CurrentBlock == Home)
					{
						TargetLocation = CurrentBlock->GetWaypointPosition(TargetWaypoint, TargetInteraction->ReceivingInteractionOffset);
					}
					else
					{
						TargetLocation = CurrentBlock->GetWaypointPosition(TargetWaypoint, TargetInteraction->InteractionOffset);
					}
				}
				//If the Pato has no interaction get a random position at it's target waypoint
				else
				{
					TargetLocation = CurrentBlock->GetRandomWaypointPosition(NextWaypoint);
				}
			}
			//If the next waypoint is not the target waypoint get an inner position on the waypoint and set it as the target position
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

void APato::ReturnHome(float DeltaTime)
{
	if (!IsValid(Home))
	{
		return;
	}
	UWaypointComponent* Door;

	if (CurrentBlock != Home)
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
			MoveToBlock(Home);
			CurrentState = EPatoState::IDLE;
		}
	}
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

}

TArray<UItemDefinition*> APato::GetEquippedItems() const
{
	TArray<UItemDefinition*> Items;

	if (IsValid(HeadSlot))
	{
		Items.AddUnique(HeadSlot);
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

void APato::EndInteraction()
{
	//Check if the Pato's animation mode is AnimationSingleNode and the interaction timer has dropped to 0
	if (PatoMesh->GetAnimationMode() == EAnimationMode::AnimationSingleNode && InteractionTimer <= 0)
	{
		UE_LOG(LogTemp, Error, TEXT("Returning to animation blueprint"));
		//Set the Animation back to the blueprint
		PatoMesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
		UpdatePatoChemistry(TargetPato, TargetInteraction->ChemistryGain);
		SetReadyToInteract(false);
		TargetPato = nullptr;


		if (CurrentBlock == Home)
		{
			UE_LOG(LogTemp, Error, TEXT("Returning to Idle"));
			SetPatoState(EPatoState::IDLE);
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Returning to Room"));
			GetGameInstance()->GetSubsystem<ULevelManager>()->AddCash(TargetInteraction->CashAmtGain);
			TargetBlock = Home;
			SetPatoState(EPatoState::RETURN_HOME);
		}
		TargetInteraction = nullptr;
	}
}

void APato::SelectPato()
{
	//CurrentState = EPatoState::SELECTED;
}

void APato::StartDragging()
{
	if (!IsValid(PlayerController))
	{
		UE_LOG(LogTemp, Error, TEXT("No valid player controller for drag"));
		return;
	}

	if (!PressCheck)
	{
		PressCheck = true;

		if (CurrentState != EPatoState::SPAWNED && CurrentState != EPatoState::IDLE)
		{
			UE_LOG(LogTemp, Warning, TEXT("Pato not in draggable state"));
			return;
		}

		FHitResult HitResult;

		const bool Hit = PlayerController->GetHitResultUnderCursorByChannel(UEngineTypes::ConvertToTraceType(ECC_Visibility), false, HitResult);

		if (!Hit || HitResult.GetActor() != this)
		{
			return;
		}

		Dragging = false;
		PressedThisPato = true;

		PressStartTime = FPlatformTime::Seconds();
		StateBeforePress = CurrentState;

		CurrentState = EPatoState::DRAGGING;

		FVector ViewLocation;
		FRotator ViewRotation;
		PlayerController->GetPlayerViewPoint(ViewLocation, ViewRotation);

		DragPlanePoint = HitResult.ImpactPoint;
		DragPlaneNormal = ViewRotation.Vector();
		DragOffset = GetActorLocation() - HitResult.ImpactPoint;
	}

	//UE_LOG(LogTemp, Log, TEXT("Cursor hit %s at %s"), *GetNameSafe(HitResult.GetActor()), *HitResult.ImpactPoint.ToString());
	
	if (!PressedThisPato)
	{
		return;
	}

	if (!Dragging)
	{
		const double HeldSeconds =
			FPlatformTime::Seconds() - PressStartTime;

		if (HeldSeconds < DragHoldSeconds)
		{
			return;
		}

		Dragging = true;
		CurrentState = EPatoState::DRAGGING;
	}

	// Everything below runs continuously while dragging.
	FVector RayOrigin;
	FVector RayDirection;

	if (!PlayerController->DeprojectMousePositionToWorld(
		RayOrigin, RayDirection))
	{
		return;
	}

	const double RayPlaneDot =
		FVector::DotProduct(RayDirection, DragPlaneNormal);

	if (FMath::IsNearlyZero(RayPlaneDot))
	{
		return;
	}

	const double DistanceAlongRay =
		FVector::DotProduct(
			DragPlanePoint - RayOrigin,
			DragPlaneNormal) / RayPlaneDot;

	if (DistanceAlongRay < 0.0)
	{
		return;
	}

	const FVector CursorWorldPosition =
		RayOrigin + RayDirection * DistanceAlongRay;

	SetActorLocation(CursorWorldPosition + DragOffset, false);
}

void APato::StopDragging()
{
	PressCheck = false;

	if (!PressedThisPato)
	{
		return;
	}

	const bool WasDragging = Dragging;
	const double HeldSeconds = FPlatformTime::Seconds() - PressStartTime;

	const bool WasClick = !WasDragging && HeldSeconds < DragHoldSeconds;

	PressedThisPato = false;
	Dragging = false;

	CurrentState = StateBeforePress;

	if (WasDragging)
	{
		// Add your Block/drop handling here.
		return;
	}

	if (WasClick && IsValid(PlayerController))
	{
		FHitResult HitResult;

		const bool bHit = PlayerController->GetHitResultUnderCursorByChannel(UEngineTypes::ConvertToTraceType(ECC_Visibility), false, HitResult);

		if (bHit && HitResult.GetActor() == this)
		{
			SelectPato();
		}
	}
}