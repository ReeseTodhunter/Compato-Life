// Fill out your copyright notice in the Description page of Project Settings.


#include "DraggablePato.h"

#include "Pato.h"
#include "Block.h"
#include "PatoManager.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/CapsuleComponent.h"

// Sets default values
ADraggablePato::ADraggablePato()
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
void ADraggablePato::BeginPlay()
{
	Super::BeginPlay();
	
	//Get a reference to the PlayerController
	PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
}

// Called every frame
void ADraggablePato::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	CurrentVelocity = 0.0f;
	CurrentLocation = Root->GetRelativeLocation();

	switch (CurrentState)
	{
		case EDraggablePatoState::PAUSED:
			break;

		case EDraggablePatoState::MOVING_TO_QUEUE:
			MovePato(DeltaTime, TargetLocation);
			break;

		case EDraggablePatoState::DRAGGING:
			FVector Intersection;
			if (GetMousePlaneIntersection(Intersection))
			{
				FVector NewLocation = Intersection + DragOffset;

				SetActorLocation(NewLocation);
			}
			break;

		case EDraggablePatoState::DROPPED:
			break;
	}
}

USkeletalMeshComponent* ADraggablePato::GetPatoMesh() const
{
	return PatoMesh;
}

// Called to bind functionality to input
void ADraggablePato::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void ADraggablePato::MovePato(float DeltaTime, FVector Target)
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

void ADraggablePato::SetTargetLocation(FVector Target)
{
	TargetLocation = Target;
}

void ADraggablePato::SetLinkedPato(APato* Pato)
{
	if (!IsValid(Pato))
	{
		UE_LOG(LogTemp, Error, TEXT("Pato being set as linked Pato reference is a null value"));
		return;
	}

	LinkedPato = Pato;
}

APato* ADraggablePato::GetLinkedPato() const
{
	if (!IsValid(LinkedPato))
	{
		UE_LOG(LogTemp, Error, TEXT("Draggable Pato has no reference to it's linked Pato"));
		return nullptr;
	}
	return LinkedPato;
}

void ADraggablePato::SetState(EDraggablePatoState State)
{
	CurrentState = State;
}

EDraggablePatoState ADraggablePato::GetState() const
{
	return CurrentState;
}

void ADraggablePato::StartDragging()
{
	if (!IsValid(PlayerController))
	{
		return;
	}

	// Set the plane depth to the Pato's current Y
	DragPlaneY = GetActorLocation().Y;

	FVector Intersection;

	// Find the mouse position
	if (!GetMousePlaneIntersection(Intersection))
	{
		return;
	}

	// Calculate offset to prevent snapping
	DragOffset = GetActorLocation() - Intersection;

	// Set the Pato to dragging
	SetState(EDraggablePatoState::DRAGGING);
}

void ADraggablePato::StopDragging()
{
	if (CurrentState != EDraggablePatoState::DRAGGING)
	{
		return;
	}

	DragOffset = FVector::ZeroVector;
	SetState(EDraggablePatoState::DROPPED);
	
	if (!IsValid(PlayerController) || !IsValid(LinkedPato))
	{
		return;
	}

	// Get the mouse position and direction in the world
	FVector RayOrigin;
	FVector RayDirection;

	if (!PlayerController->DeprojectMousePositionToWorld(
		RayOrigin, RayDirection))
	{
		return;
	}

	// Trace from the mouse into the scene
	FVector TraceEnd = RayOrigin + (RayDirection * 100000.0f);

	FHitResult HitResult;
	FCollisionQueryParams TraceParams;

	// Don't let the draggable Pato block the trace
	TraceParams.AddIgnoredActor(this);
	TraceParams.AddIgnoredActor(LinkedPato);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		RayOrigin,
		TraceEnd,
		ECC_Visibility,
		TraceParams
	);

	if (!bHit)
	{
		return;
	}

	// Check whether we hit a Block
	ABlock* TargetBlock = Cast<ABlock>(HitResult.GetActor());

	AddToBlock(TargetBlock);

	//if (!IsValid(TargetBlock)|| !IsValid(PatoManager))
	//{
	//	return;
	//}

	//// Check whether the Block already has a Pato
	//if (IsValid(TargetBlock->GetPato()))
	//{
	//	UE_LOG(LogTemp, Warning, TEXT("Block already occupied!"));
	//	return;
	//}

	//// Add our linked Pato to the empty Block
	//TargetBlock->AddPatoToBlock(LinkedPato);

	////Add the Pato to the list of Pato's once it's in a block
	//PatoManager->AddToPatoList(LinkedPato);

	//// Allow the linked Pato to start behaving normally
	//LinkedPato->SetPatoState(EPatoState::IDLE);

	//UE_LOG(LogTemp, Log, TEXT("Pato successfully added to Block!"));

	////Remove the Pato from the Queue first
	//PatoManager->RemoveFromPatoQueue(this);

	//// Remove the draggable representation
	//Destroy();
}

void ADraggablePato::AddToBlock(ABlock* Block)
{
	if (!IsValid(Block) || !IsValid(PatoManager))
	{
		return;
	}

	// Check whether the Block already has a Pato
	if (IsValid(Block->GetPato()))
	{
		UE_LOG(LogTemp, Warning, TEXT("Block already occupied!"));
		return;
	}

	// Add our linked Pato to the empty Block
	Block->AddPatoToBlock(LinkedPato);

	//Add the Pato to the list of Pato's once it's in a block
	PatoManager->AddToPatoList(LinkedPato);

	// Allow the linked Pato to start behaving normally
	LinkedPato->SetPatoState(EPatoState::IDLE);

	UE_LOG(LogTemp, Log, TEXT("Pato successfully added to Block!"));

	//Remove the Pato from the Queue first
	PatoManager->RemoveFromPatoQueue(this);

	// Remove the draggable representation
	Destroy();
}

bool ADraggablePato::GetMousePlaneIntersection(FVector& OutIntersection)
{
	if (!IsValid(PlayerController))
	{
		return false;
	}

	FVector RayOrigin;
	FVector RayDirection;

	if (!PlayerController->DeprojectMousePositionToWorld(RayOrigin, RayDirection))
	{
		return false;
	}

	FVector PlaneNormal(0.0f, 1.0f, 0.0f);
	FVector PlanePoint(0.0f, DragPlaneY, 0.0f);

	float Denominator = FVector::DotProduct(RayDirection, PlaneNormal);

	if (FMath::IsNearlyZero(Denominator))
	{
		return false;
	}
	
	float Distance = FVector::DotProduct(PlanePoint - RayOrigin, PlaneNormal) / Denominator;

	if (Distance < 0.0f)
	{
		return false;
	}

	FPlane DragPlane(PlanePoint, PlaneNormal);

	OutIntersection = FMath::RayPlaneIntersection(RayOrigin, RayDirection, DragPlane);

	return true;
}

void ADraggablePato::SetPatoManager(APatoManager* Manager)
{
	PatoManager = Manager;
}