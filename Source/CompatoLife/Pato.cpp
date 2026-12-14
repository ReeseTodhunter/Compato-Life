// Fill out your copyright notice in the Description page of Project Settings.


#include "Pato.h"

#include "Block.h"
#include "WaypointComponent.h"
#include "ItemDefinition.h"
#include "Inventory.h"
#include "LevelManager.h"
#include "PatoManager.h"
#include "Interaction.h"
#include "PatoEye.h"
#include "PatoEye.h"
#include "PatoNeeds.h"
#include "PatoStatsWidget.h"
#include "Furniture.h"
#include "PlayerPawn.h"
#include "OutsideWaypoint.h"
#include "PatoInfoWidget.h"
#include "InventoryPanel.h"
#include "Bin.h"

#include "Kismet/KismetMathLibrary.h"
#include "Components/WidgetComponent.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "EnhancedInputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "Sound/SoundBase.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "NiagaraComponent.h"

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

	//Setup the PatoEye Component
	PatoEye = CreateDefaultSubobject<UPatoEye>(TEXT("PatoEye"));

	//Setup the Pato stats widget
	StatsWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("StatsWidget"));
	StatsWidget->SetupAttachment(Root);
	//StatsWidget->SetDrawSize(FVector2D(220.0f, 130.0f));
	StatsWidget->SetPivot(FVector2D(0.5f, 1.0f));
	StatsWidget->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	StatsWidget->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	StatsWidget->SetVisibility(false);
	StatsWidget->SetWidgetSpace(EWidgetSpace::World);
	StatsWidget->SetAbsolute(false, true, false);


	//Setup the PatoNeeds Component
	PatoNeeds = CreateDefaultSubobject<UPatoNeeds>(TEXT("PatoNeeds"));
}

// Called when the game starts or when spawned
void APato::BeginPlay()
{
	Super::BeginPlay();

	SetReadyToInteract(false);

	PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerController->InputComponent))
	{
		EIC->BindAction(IA_LeftClick, ETriggerEvent::Started, this, &APato::StartDragging);
		EIC->BindAction(IA_LeftClick, ETriggerEvent::Completed, this, &APato::StopDragging);
	}

	PatoEye->Setup();

	OriginalScale = GetActorScale();
}

// Called every frame
void APato::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	APlayerCameraManager* CameraManager = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0);

	if (!IsValid(CameraManager))
	{
		return;
	}

	FVector CameraLocation = CameraManager->GetCameraLocation();

	FVector WidgetLocation = StatsWidget->GetComponentLocation();

	FRotator TargetRotation = UKismetMathLibrary::FindLookAtRotation(WidgetLocation, CameraLocation);

	StatsWidget->SetWorldRotation(TargetRotation);

	CurrentScale = GetActorScale();

	if (CurrentScale != TargetScale)
	{
		FVector NewScale = FMath::VInterpConstantTo(CurrentScale, TargetScale, DeltaTime, ScaleSpeed);
		SetActorScale3D(NewScale);
	}
	else if (GetActorScale() != OriginalScale)
	{
		TargetScale = OriginalScale;
	}

	CurrentVelocity = 0.0f;
	CurrentLocation = Root->GetRelativeLocation();

	if (PressedThisPato && PressCheck && CurrentState != EPatoState::DRAGGING)
	{
		if (DragTimer < DragHoldSeconds)
		{
			DragTimer += DeltaTime;
		}
		else
		{
			AnimationBeforeGrab = nullptr;

			if (PatoMesh->GetAnimationMode() == EAnimationMode::AnimationSingleNode)
			{
				UAnimSingleNodeInstance* AnimInstance = PatoMesh->GetSingleNodeInstance();

				if (IsValid(AnimInstance))
				{
					AnimationBeforeGrab = Cast<UAnimSequence>(AnimInstance->GetCurrentAsset());
				}
			}
			StateBeforePress = CurrentState;
			CurrentState = EPatoState::DRAGGING;

			if (PatoMesh->GetAnimationMode() == EAnimationMode::AnimationBlueprint)
			{
				PatoMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
				PatoMesh->PlayAnimation(PatoManager->GetDraggingAnimation(), true);
			}
			else
			{
				PatoMesh->PlayAnimation(PatoManager->GetDraggingAnimation(), true);
			}
		}
	}

	switch (CurrentState)
	{
		case EPatoState::PAUSED:
		{
			break;
		}

		case EPatoState::SPAWNED:
		{
			//Move Pato through the outside waypoints
			WanderOutside(DeltaTime);
			break;
		}

		case EPatoState::LEAVING:
		{			
			PatoLeaves(DeltaTime);

			if (IsValid(PatoInfoWidget))
				PatoInfoWidget->OnCloseButtonClicked();

			break;
		}

		case EPatoState::DRAGGING:
		{
			if (!IsValid(PlayerController))
			{
				return;
			}

			FVector RayOrigin;
			FVector RayDirection;

			if (!PlayerController->DeprojectMousePositionToWorld(RayOrigin, RayDirection))
			{
				return;
			}

			if (FMath::IsNearlyZero(FVector::DotProduct(RayDirection, DragPlaneNormal)))
			{
				return;
			}

			const FVector MouseWorldPosition = FMath::RayPlaneIntersection(RayOrigin, RayDirection, FPlane(DragPlanePoint, DragPlaneNormal));

			this->SetActorLocation(MouseWorldPosition + DragOffset);

			if (!RotateToFace(RayOrigin, DeltaTime))
			{
			}

			break;
		}

		case EPatoState::IDLE:
		{
			
			//Wander while idle
			Wander(DeltaTime, true);

			break;
		}

		case EPatoState::RETURN_HOME:
		{
			//Return to home block
			ReturnHome(DeltaTime);

			break;
		}

		case EPatoState::INTERACTING:
		{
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

				if(CurrentAnimationTimer != 0.0f && InteractionTimer > 0.0f)
					PatoNeeds->AddNeed(EPatoNeed::Social, (InteractionTimer / CurrentAnimationTimer * 100));
			}

			//If the TargetWaypoint Type is not the interaction Waypoint type and the interaction Waypoint type is not ANY
			if ((TargetWaypoint->GetWaypointType() != TargetInteraction->WaypointType) && (TargetInteraction->WaypointType != EWaypointType::ANY))
			{
				//Reset the target waypoint
				SetTargetWaypoint(CurrentBlock->GetWaypointOfType(TargetInteraction->WaypointType));
			}

			if (TargetInteraction->WaypointType == EWaypointType::ANY && TargetWaypoint != TargetPato->GetTargetWaypoint())
			{
				SetTargetWaypoint(TargetPato->GetTargetWaypoint());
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
		}

		case EPatoState::SELECTED:
		{
			if (IsValid(PatoInfoWidget))
			{
				PatoInfoWidget->UpdateAllBars();
			}

			FVector PlayerPos = GetActorLocation();
			PlayerPos.Y = -1000.0f;
			PlayerPos.Z -= 200.0f;

			if (!RotateToFace(PlayerPos, DeltaTime))
			{
			}

			break;
		}

		case EPatoState::MINIGAME:
		{
			//=====================================
			//=====ADD IN ANIMATION SWITCH CODE====
			//=====================================

			//Run wander with no pauses
			Wander(DeltaTime, false);

			break;
		}

		case EPatoState::NEEDY:
		{
			if (!IsValid(Home) || !IsValid(ActiveNeedFurniture))
			{
				ResetPatoNeedyState();
				break;
			}

			switch (ActiveNeed)
			{
				case EPatoNeed::Energy:
				{
					PatoNeeds->GetPatoconComponent()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
					PatoNeeds->GetPatoconComponent()->SetRelativeLocation(FVector(60.0f, 0.0f, 50.0f));

					FVector FXSpawnLocation = ActiveNeedFurniture->GetActorLocation();
					FXSpawnLocation += FVector(0.0f, 0.0f, 50.0f);

					SetPatoNeedyPos(EPatoNeed::Energy);

					if(!IsValid(Home->GetActiveFX()))
					{
						Home->SpawnFX(FXSpawnLocation, Sleepy, FVector(1.0f, 1.0f, 1.0f), false);
					}

					PatoNeeds->AddNeed(EPatoNeed::Energy, PatoNeeds->GetDecayRate(EPatoNeed::Energy)* DeltaTime * 8);

					break;
				}

				case EPatoNeed::Boredom:
				{
					FVector FXSpawnLocation = ActiveNeedFurniture->GetActorLocation();
					
					SetPatoNeedyPos(EPatoNeed::Boredom);

					if (!IsValid(Home->GetActiveFX()))
					{
						if (ActiveNeedFurniture->GetFurnitureType() == EFurnitureType::TVSet || ActiveNeedFurniture->GetFurnitureType() == EFurnitureType::TV)
						{
							FXSpawnLocation += FVector(0.0f, 0.0f, 60.0f);
							Home->SpawnFX(FXSpawnLocation, MusicNotes, FVector(1.0f, 1.0f, 1.0f), false);
						}
						else if(ActiveNeedFurniture->GetFurnitureType() == EFurnitureType::Chair)
						{
							FXSpawnLocation += FVector(0.0f, 0.0f, 120.0f);
							Home->SpawnFX(FXSpawnLocation, Laughing, FVector(1.0f, 1.0f, 1.0f), false);
						}
					}

					PatoNeeds->AddNeed(EPatoNeed::Boredom, PatoNeeds->GetDecayRate(EPatoNeed::Boredom)* DeltaTime * 8);

					break;
				}
			}

			break;
		}
	}
}

void APato::SetupEyeMat()
{
	PatoEye->Setup();
}

void APato::SetName(FString Name)
{
	PatoName = Name;
}

FString APato::GetName() const
{
	return PatoName;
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

void APato::RandomisePatoStats()
{
	PatoTraits.Charisma = FMath::RandRange(0, 10);
	PatoTraits.Creativity = FMath::RandRange(0, 10);
	PatoTraits.Dexterity = FMath::RandRange(0, 10);
	PatoTraits.Resilience = FMath::RandRange(0, 10);
	PatoTraits.Intelligence = FMath::RandRange(0, 10);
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

void APato::SetSavedChemistry(APato* Pato, int32 Chemistry)
{
	if (IsValid(Pato))
		PatoTraits.Chemistry.Add(Pato, Chemistry);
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

APato* APato::SetupInteraction(APato* Pato)
{
	if (!IsValid(Pato) || Pato == this)
	{
		return nullptr;
	}

	//Check the Pato's compatibility
	CheckCompatibility(Pato);

	return nullptr;
}

void APato::CheckCompatibility(APato* Pato)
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
	FVector Direction = Target - CurrentLocation;
	Direction.Z = 0.0f;

	FRotator TargetRotation = Root->GetRelativeRotation();

	if (!Direction.IsNearlyZero())
	{
		TargetRotation.Yaw = Direction.Rotation().Yaw;
	}

	//Keep the Pato upright.
	TargetRotation.Pitch = 0.0f;
	TargetRotation.Roll = 0.0f;

	FRotator NewRot = FMath::RInterpTo(Root->GetRelativeRotation(), TargetRotation, DeltaTime, 5.0f);
	FVector NewPos = FMath::VInterpConstantTo(CurrentLocation, Target, DeltaTime, MoveSpeed);
	//if (!IsValid(CurrentBlock))
	//{
	//	//Move Pato faster when queuing
	//	NewPos = FMath::VInterpConstantTo(CurrentLocation, Target, DeltaTime, MoveSpeed );
	//}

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
	if (FVector::Distance(CurrentLocation, TargetLocation) >= ThresholdDistance) // =================== BANDAID FIX ===================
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
		UE_LOG(LogTemp, Warning, TEXT("No valid block or current waypoint"));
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
			UE_LOG(LogTemp, Warning, TEXT("TargetWaypoint == CurrentWaypoint"));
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

	WanderWaitTimer = 0;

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

	WanderWaitTimer = 0;
	if (IsValid(ClaimedOutsideWaypoint))
	{
		ClaimedOutsideWaypoint->SetOccupied(false);
		ClaimedOutsideWaypoint = nullptr;
	}

	//==================== BANDAID FIX LATER ==================== 
	PatoNeeds->CalculateNeeds(PatoTraits, Home, EFurnitureType::Bed);
	PatoNeeds->CalculateNeeds(PatoTraits, Home, EFurnitureType::TVSet);
	PatoNeeds->CalculateNeeds(PatoTraits, Home, EFurnitureType::Mirror);
	PatoNeeds->CalculateNeeds(PatoTraits, Home, EFurnitureType::Chair);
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
	if (CurrentState == EPatoState::IDLE || CurrentState == EPatoState::SELECTED)
	{
		int32 Saturation = FMath::RandRange(Item->Saturation.X, Item->Saturation.Y);

		PatoNeeds->AddNeed(EPatoNeed::Hunger, Saturation);
	}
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
		CurrentAnimationTimer = InteractionTimer;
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

		CurrentAnimationTimer = 0.0f;
		TargetInteraction = nullptr;
	}
}

void APato::SelectPato()
{
	if(CurrentState != EPatoState::IDLE && CurrentState != EPatoState::LEAVING)
		return;

	APlayerPawn* PP = Cast<APlayerPawn>(PlayerController->GetPawn());

	if (PP->GetIsBlockSelected())
	{
		PP->SetIsPatoSelected(true);
		PP->SetIsBlockSelected(false);
		Cast<APlayerPawn>(PlayerController->GetPawn())->EndBlockSelected();
	}
	else
		return;

	CurrentState = EPatoState::SELECTED;

	if(!IsValid(PatoInfoWidget))
		PatoInfoWidget = CreateWidget<UPatoInfoWidget>(PlayerController, PatoInfoWidgetClass);

	if (PatoInfoWidget)
	{
		PatoInfoWidget->AddToViewport();
		PatoInfoWidget->InitializeWidget(this);
		PatoInfoWidget->UpdateAllBars();
	}
	
	if (IsValid(InventoryPanelRef))
		InventoryPanelRef->OnFoodTabButtonClicked();

	if (!IsValid(InventoryPanelRef))
	{
		TArray<UUserWidget*> FoundWidgets;

		UWidgetBlueprintLibrary::GetAllWidgetsOfClass(GetWorld(), FoundWidgets, UInventoryPanel::StaticClass(), false);

		if (FoundWidgets.Num() > 0)
			InventoryPanelRef = Cast<UInventoryPanel>(FoundWidgets[0]);
	}

}

void APato::StartDragging()
{
	if (!IsValid(PlayerController))
	{
		UE_LOG(LogTemp, Error, TEXT("No valid player controller for drag"));
		return;
	}

	if (CurrentState != EPatoState::SPAWNED && (CurrentState != EPatoState::IDLE) && (CurrentState != EPatoState::NEEDY))
	{
		UE_LOG(LogTemp, Warning, TEXT("Pato not in draggable state"));
		return;
	}

	//Get the mouse position and direction in the world
	FVector RayOrigin;
	FVector RayDirection;

	if (!PlayerController->DeprojectMousePositionToWorld(RayOrigin, RayDirection))
	{
		return;
	}

	FVector TraceEnd = RayOrigin + (RayDirection * 10000);
	FHitResult HitResult;

	if (!GetWorld()->LineTraceSingleByChannel(HitResult, RayOrigin, TraceEnd, ECC_Visibility))
	{
		return;
	}

	if (HitResult.GetActor() != this)
	{
		return;
	}

	if (!PressCheck)
	{
		PressCheck = true;
	}

	//Play on clicked sound
	if (!ClickSounds.IsEmpty())
	{
		const int32 RandomIndex = FMath::RandRange(0, ClickSounds.Num() - 1);
		const float Pitch = FMath::FRandRange(0.9f, 1.1f);
		const float Volume = 0.3f;
		UGameplayStatics::PlaySoundAtLocation(this, ClickSounds[RandomIndex], GetActorLocation(), Volume, Pitch);
		UE_LOG(LogTemp, Log, TEXT("Played Quack"));
	}

	TargetScale = OriginalScale * 0.9f;

	StartDragTransform = GetActorTransform();

	//Dragging = false;
	PressedThisPato = true;
	DragTimer = 0.0f;

	//PressStartTime = FPlatformTime::Seconds();
	DragOffset = GetActorLocation() - HitResult.ImpactPoint;
	DragPlanePoint = HitResult.ImpactPoint;

	FVector CameraLocation;
	FRotator CameraRotation;

	//Get the camera's location and rotation
	PlayerController->GetPlayerViewPoint(CameraLocation, CameraRotation);
	//Face the plane towards the camera.
	DragPlaneNormal = CameraRotation.Vector();

	//===============================================================================
	/*if (!Dragging)
	{
		if (FPlatformTime::Seconds() - PressStartTime < DragHoldSeconds)
		{
			return;
		}

		Dragging = true;
		StateBeforePress = CurrentState;
		CurrentState = EPatoState::DRAGGING;
	}*/

	if (!PlayerController->DeprojectMousePositionToWorld(RayOrigin, RayDirection))
	{
		return;
	}

	const double RayPlaneDot = FVector::DotProduct(RayDirection, DragPlaneNormal);

	if (FMath::IsNearlyZero(RayPlaneDot))
	{
		return;
	}

	const double DistanceAlongRay =	FVector::DotProduct(DragPlanePoint - RayOrigin,	DragPlaneNormal) / RayPlaneDot;

	if (DistanceAlongRay < 0.0)
	{
		return;
	}

	const FVector CursorWorldPosition =
		RayOrigin + RayDirection * DistanceAlongRay;

	SetActorLocation(CursorWorldPosition + DragOffset, false);

	if (PressedThisPato)
	{
		if (CurrentState == EPatoState::NEEDY)
		{
			ResetPatoNeedyState();
		}
	}
}

void APato::StopDragging()
{
	PressCheck = false;
	
	if (!PressedThisPato)
	{
		return;
	}

	if (CurrentState == EPatoState::DRAGGING)
	{
		//Restore the Pato's orignal position
		SetActorTransform(StartDragTransform);

		if (!IsValid(PlayerController))
		{
			SetPatoState(StateBeforePress);
			PressedThisPato = false;
			if (!IsValid(AnimationBeforeGrab))
			{
				PatoMesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
			}
			else
			{
				PatoMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
				PatoMesh->PlayAnimation(AnimationBeforeGrab, true);
			}
		}

		FVector RayOrigin;
		FVector RayDirection;

		if (!PlayerController->DeprojectMousePositionToWorld(RayOrigin, RayDirection))
		{
			return;
		}

		FCollisionQueryParams TraceParams;

		TraceParams.AddIgnoredActor(this);
		if (IsValid(Home))
			TraceParams.AddIgnoredActor(Home);

		FVector TraceEnd = RayOrigin + (RayDirection * 10000);
		FHitResult HitResult;

		if (!GetWorld()->LineTraceSingleByChannel(HitResult, RayOrigin, TraceEnd, ECC_Visibility, TraceParams))
		{
			SetPatoState(StateBeforePress);
			PressedThisPato = false;
			if (!IsValid(AnimationBeforeGrab))
			{
				PatoMesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
			}
			else
			{
				PatoMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
				PatoMesh->PlayAnimation(AnimationBeforeGrab, true);
			}
			return;
		}

		ABlock* HitBlock = Cast<ABlock>(HitResult.GetActor());

		if (!IsValid(HitBlock))
		{
			ABin* HitBin = Cast<ABin>(HitResult.GetActor());

			if (!IsValid(HitBin))
			{
				SetPatoState(StateBeforePress);
				PressedThisPato = false;
				if (!IsValid(AnimationBeforeGrab))
				{
					PatoMesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
				}
				else
				{
					PatoMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
					PatoMesh->PlayAnimation(AnimationBeforeGrab, true);
				}

				HitFurniture(HitResult);

				return;
			}

			WanderWaitTimer = HitBin->GetTimer();

			if (!IsValid(Home))
			{
				SetPatoState(StateBeforePress);
				if (IsValid(ClaimedOutsideWaypoint))
				{
					ClaimedOutsideWaypoint->SetOccupied(false);
				}
			}
			else
			{
				ABlock* PatoBlock = Home;

				SetPatoState(EPatoState::SPAWNED);
				Evicted = true;
				Home = nullptr;
				PatoBlock->ResetBlock();
				PatoManager->RemoveFromPatoList(this);
			}

			UAnimSequence* Animation = HitBin->GetPatoAnimation();

			if (IsValid(Animation))
			{
				SetActorTransform(HitBin->GetPatoTransform());

				PatoMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
				PatoMesh->PlayAnimation(Animation, true);
			}

			AOutsideWaypoint* Waypoint = HitBin->GetConnectedWaypoint();

			if (!IsValid(Waypoint))
			{
				return;
			}

			CurrentOutsideWaypoint = Waypoint;
			BinWaypoint = Waypoint;
			TargetOutsideWaypoint = Waypoint->GetNextWaypoint();

			PressedThisPato = false;
			return;
		}

		if (!HitBlock->GetIsOwned())
		{
			SetPatoState(StateBeforePress);
			PressedThisPato = false;
			if (!IsValid(AnimationBeforeGrab))
			{
				PatoMesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
			}
			else
			{
				PatoMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
				PatoMesh->PlayAnimation(AnimationBeforeGrab, true);
			}
			return;
		}

		APato* TargetBlockPato = HitBlock->GetPato();

		if (!IsValid(Home))
		{
			if (!IsValid(PatoManager))
			{
				SetPatoState(StateBeforePress);
				PressedThisPato = false;
				if (!IsValid(AnimationBeforeGrab))
				{
					PatoMesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
				}
				else
				{
					PatoMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
					PatoMesh->PlayAnimation(AnimationBeforeGrab, true);
				}
				return;
			}

			if (IsValid(TargetBlockPato))
			{
				SetPatoState(StateBeforePress);
				PressedThisPato = false;
				if (!IsValid(AnimationBeforeGrab))
				{
					PatoMesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
				}
				else
				{
					PatoMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
					PatoMesh->PlayAnimation(AnimationBeforeGrab, true);
				}
				return;
			}

			HitBlock->AddPatoToBlock(this);

			PatoManager->AddToPatoList(this);
			PatoManager->RemoveFromPatoQueue(this);

			SetPatoState(EPatoState::IDLE);
			PressedThisPato = false;
			if (PatoMesh->GetAnimationMode() == EAnimationMode::AnimationSingleNode)
			{
				PatoMesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
			}
		}
		else
		{
			if (!IsValid(TargetBlockPato))
			{
				SetPatoState(StateBeforePress);
				PressedThisPato = false;
				if (!IsValid(AnimationBeforeGrab))
				{
					PatoMesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
				}
				else
				{
					PatoMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
					PatoMesh->PlayAnimation(AnimationBeforeGrab, true);
				}
				return;
			}

			if (IsValid(TargetBlockPato))
			{
				if (TargetBlockPato->GetPatoState() != EPatoState::IDLE)
				{
					SetPatoState(StateBeforePress);
					PressedThisPato = false;
					if (!IsValid(AnimationBeforeGrab))
					{
						PatoMesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
					}
					else
					{
						PatoMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
						PatoMesh->PlayAnimation(AnimationBeforeGrab, true);
					}
					return;
				}

				SetTargetPato(TargetBlockPato);
				TargetBlock = TargetPato->Home;

				CheckCompatibility(TargetPato);
				TargetInteraction = PatoManager->GetInteraction(this, TargetPato, TargetBlock);

				if (!IsValid(TargetInteraction))
				{
					SetPatoState(StateBeforePress);
					PressedThisPato = false;
					TargetBlock = Home;
					TargetPato = nullptr;
					if (!IsValid(AnimationBeforeGrab))
					{
						PatoMesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
					}
					else
					{
						PatoMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
						PatoMesh->PlayAnimation(AnimationBeforeGrab, true);
					}
					return;
				}

				TargetPato->SetTargetPato(this);
				TargetPato->SetInteraction(TargetInteraction);

				SetPatoState(EPatoState::INTERACTING);
				TargetPato->SetPatoState(EPatoState::INTERACTING);

				MoveToBlock(TargetBlock);
				PressedThisPato = false;
				if (PatoMesh->GetAnimationMode() == EAnimationMode::AnimationSingleNode)
				{
					PatoMesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
				}
			}
		}
	}
	else
	{
		PressedThisPato = false;
		SelectPato();
	}
}

void APato::StartHover()
{
	if (CurrentState == EPatoState::SPAWNED)
	{
		UE_LOG(LogTemp, Warning, TEXT("Attempting to show stats widget"));

		if (!IsValid(StatsWidget))
		{
			UE_LOG(LogTemp, Error, TEXT("Invalid Stats Widget Component"));
			return;
		}

		if (!IsValid(StatsWidget->GetWidgetClass()))
		{
			UE_LOG(LogTemp, Error, TEXT("No Widget Class assigned"));
			return;
		}

		StatsWidget->InitWidget();

		UPatoStatsWidget* Widget = Cast<UPatoStatsWidget>(StatsWidget->GetUserWidgetObject());

		StatsWidget->SetRelativeLocation(FVector(0.0f, 0.0f, 90.0f));
		StatsWidget->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));

		if (!IsValid(Widget))
		{
			UE_LOG(LogTemp, Error, TEXT("Invalid Pato Stats Widget Instance"));
			return;
		}

		Widget->UpdateStats(PatoName, PatoTraits.Charisma, PatoTraits.Creativity, PatoTraits.Dexterity, PatoTraits.Intelligence, PatoTraits.Resilience);

		StatsWidget->SetVisibility(true);

		UE_LOG(LogTemp, Warning, TEXT("Stats Widget successfully shown"));
	}
}

void APato::EndHover()
{
	StatsWidget->SetVisibility(false);
}

void APato::SetPatoID(int32 ID)
{
	PatoID = ID;
}

void APato::SetPatoTraits(FST_PatoStats Stats)
{
	PatoTraits.Charisma = Stats.Charisma;
	PatoTraits.Creativity = Stats.Creativity;
	PatoTraits.Intelligence = Stats.Intelligence;
	PatoTraits.Dexterity = Stats.Dexterity;
	PatoTraits.Resilience = Stats.Resilience;
}

void APato::SetPatoColorID(int32 ID)
{
	PatoColorID = ID;
}

void APato::SetPatoEyeID(int32 ID)
{
	PatoEyeID = ID;
}

void APato::ResetPatoNeedyState()
{
	EndAnimation();
	if (CurrentState == EPatoState::NEEDY)
		CurrentState = EPatoState::IDLE;
	
	if (IsValid(Home))
		Home->DestroyFX(Home->GetActiveFX());

	ActiveNeed = EPatoNeed::None;
	ActiveNeedFurniture = nullptr;
	TargetScale = FVector(1.0f, 1.0f, 1.0f);
	WanderWaitTimer = 0.0f;

	PatoNeeds->GetPatoconComponent()->SetWorldRotation(FRotator(0.f, -90.f, 0.f));
	PatoNeeds->GetPatoconComponent()->SetRelativeLocation(FVector(0.0f, 0.0f, 110.0f));
}

void APato::HitFurniture(FHitResult HitResult)
{
	//Checks if Pato Has been dropped on any furniture item
	AFurniture* HitFurniture = Cast<AFurniture>(HitResult.GetActor());

	if (!IsValid(HitFurniture) || HitFurniture->GetHomeBlock() != Home)
		return;

	CurrentState = EPatoState::NEEDY;
	ActiveNeedFurniture = HitFurniture;

	switch (HitFurniture->GetFurnitureType())
	{
		case EFurnitureType::Bed:
			ActiveNeed = EPatoNeed::Energy;
			break;

		case EFurnitureType::Chair:
			ActiveNeed = EPatoNeed::Boredom;

			break;

		case EFurnitureType::TVSet:
			ActiveNeed = EPatoNeed::Boredom;

			break;

		case EFurnitureType::Mirror:
			ResetPatoNeedyState();
			break;

		case EFurnitureType::TV:
			ActiveNeed = EPatoNeed::Boredom;
			break;
	}

	PatoNeeds->RandomPatocon(ActiveNeed);
}

void APato::UpdatePatoNeeds(EFurnitureType FurnitureType)
{
	PatoNeeds->CalculateNeeds(PatoTraits, Home, FurnitureType);
}

void APato::SetPatoNeedyPos(EPatoNeed Need)
{
	FTransform NeedLocation = ActiveNeedFurniture->GetFurnitureTransform();
	UAnimSequence* NeedAnimation = ActiveNeedFurniture->GetFurnitureAnimation();
	SetActorRelativeTransform(NeedLocation);

	if (PatoMesh->GetAnimationMode() == EAnimationMode::AnimationBlueprint && InteractionTimer <= 0)
	{
		//Set animation mode to single node and play the animation once
		PatoMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
		PatoMesh->PlayAnimation(NeedAnimation, true);
	}
}

void APato::EndAnimation()
{
	if (PatoMesh->GetAnimationMode() == EAnimationMode::AnimationSingleNode)
	{
		//Set the Animation back to the blueprint
		PatoMesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
	}
}

void APato::WanderOutside(float DeltaTime)
{
	if (!IsValid(CurrentOutsideWaypoint))
	{
		UE_LOG(LogTemp, Error, TEXT("No current outside waypoint"));
		return;
	}

	if (!IsValid(TargetOutsideWaypoint))
	{
		TargetOutsideWaypoint = CurrentOutsideWaypoint->GetNextWaypoint();
		TargetLocation = TargetOutsideWaypoint->GetPositionInWaypoint();
	}

	if (CurrentOutsideWaypoint == ClaimedOutsideWaypoint || CurrentOutsideWaypoint == BinWaypoint)
	{
		if(WanderWaitTimer > 0)
		{
			WanderWaitTimer -= DeltaTime;
			return;
		}
		else if (Evicted)
		{
			Destroy();
		}
		else if (CurrentOutsideWaypoint->GetWaypointType() == EOutsideWaypointType::INTERACTION && !IsValid(BinWaypoint))
		{
			CurrentOutsideWaypoint->SetOccupied(false);
			ClaimedOutsideWaypoint = nullptr;
		}
		BinWaypoint = nullptr;
	}

	if (PatoMesh->GetAnimationMode() == EAnimationMode::AnimationSingleNode)
	{
		PatoMesh->SetAnimationMode(EAnimationMode::AnimationBlueprint);
		SetActorLocation(CurrentOutsideWaypoint->GetPositionInWaypoint());
	}

	if (CurrentLocation != TargetLocation)
	{
		MovePato(DeltaTime, TargetLocation);
		return;
	}

	PreviousOutsideWaypoint = CurrentOutsideWaypoint;
	CurrentOutsideWaypoint = TargetOutsideWaypoint;

	EOutsideWaypointType WaypointType = CurrentOutsideWaypoint->GetWaypointType();
	
	switch(WaypointType)
	{
		case EOutsideWaypointType::INTERACTION:
		{
			if (CurrentOutsideWaypoint->GetOccupied() || FMath::RandRange(0, 10) <= 3)
			{
				TargetOutsideWaypoint = CurrentOutsideWaypoint->GetNextWaypoint(PreviousOutsideWaypoint);
				TargetLocation = TargetOutsideWaypoint->GetPositionInWaypoint();
				return;
			}

			ClaimedOutsideWaypoint = CurrentOutsideWaypoint;
			CurrentOutsideWaypoint->SetOccupied(true);
			WanderWaitTimer = FMath::RandRange(30.0f, 60.0f);

			UAnimSequence* Animation = CurrentOutsideWaypoint->GetWaypointAnimation();
			FTransform InteractionTransform = CurrentOutsideWaypoint->GetWaypointTransform() * CurrentOutsideWaypoint->GetActorTransform();
			
			
			if (IsValid(Animation))
			{
				SetActorTransform(InteractionTransform);

				PatoMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
				PatoMesh->PlayAnimation(Animation, true);
			}
			break;
		}
		case EOutsideWaypointType::REROLL:
		{
			if (IsValid(PatoManager))
			{
				PatoManager->RandomisePato(this);
			}
			break;
		}
	}

	TargetOutsideWaypoint = CurrentOutsideWaypoint->GetNextWaypoint(PreviousOutsideWaypoint);
	TargetLocation = TargetOutsideWaypoint->GetPositionInWaypoint();
}

void APato::SetCurrentOutsideWaypoint(AOutsideWaypoint* Waypoint)
{
	if (!IsValid(Waypoint))
	{
		UE_LOG(LogTemp, Error, TEXT("Attempted to set current waypoint to Invalid Waypoint"));
		return;
	}

	CurrentOutsideWaypoint = Waypoint;
}

void APato::SetTargetOutsideWaypoint(AOutsideWaypoint* Waypoint)
{
	if (!IsValid(Waypoint))
	{
		UE_LOG(LogTemp, Error, TEXT("Attempted to set target waypoint to Invalid Waypoint"));
		return;
	}

	TargetOutsideWaypoint = Waypoint;
}

void APato::PatoLeaves(float DeltaTime)
{
	UWaypointComponent* Door = Home->GetDoorWaypoint();
	if (TargetWaypoint != Door)
	{
		SetTargetWaypoint(Door);
	}

	MoveToWaypoint(DeltaTime);

	if (CurrentWaypoint == Door)
	{
		PatoManager->RemoveFromPatoList(this);
		Home->ResetBlock();
		Destroy();
	}
}

void APato::SetEvicted(bool IsEvicted)
{
	Evicted = IsEvicted;
}

bool APato::GetEvicted() const
{
	return Evicted;
}