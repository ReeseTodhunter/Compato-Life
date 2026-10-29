// Fill out your copyright notice in the Description page of Project Settings.


#include "DraggablePato.h"

#include "Pato.h"
#include "Block.h"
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
}

// Called when the game starts or when spawned
void ADraggablePato::BeginPlay()
{
	Super::BeginPlay();
	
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
			break;

		case EDraggablePatoState::DROPPED:
			break;
	}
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