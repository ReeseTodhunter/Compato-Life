// Fill out your copyright notice in the Description page of Project Settings.


#include "Rent.h"
#include "Block.h"
#include "Pato.h"

// Sets default values for this component's properties
URent::URent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

// Called when the game starts
void URent::BeginPlay()
{
	Super::BeginPlay();

	ParentBlock = Cast<ABlock>(GetOwner());
	RentTimer = DefaultRentTimer;
	
}

// Called every frame
void URent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!IsValid(ParentBlock->GetPato()))
		return;

	APato* Pato = ParentBlock->GetPato();

	if (Pato->GetPatoNeeds()->GetHappiness() < 0.4f || Pato->GetPatoState() != EPatoState::IDLE)
		return;

	if (RentTimer < 0)
		DisplayRent();
	else
		RentTimer -= DeltaTime;
}

void URent::DisplayRent()
{
	if (ParentBlock->GetBlockStatusActive())
		return;

	APato* Pato = ParentBlock->GetPato();
	Pato->SetPatoState(EPatoState::RENT);
	Happiness = Pato->GetPatoNeeds()->GetHappiness();
	
	ParentBlock->UpdateBlockStatusMesh(EBlockStatus::Rent);
	ParentBlock->ToggleBlockStatus();
}

float URent::GetCurrentRent()
{
	RentTimer = DefaultRentTimer;
	return (BaseRent * (Happiness / 100.0f)) + ParentBlock->GetRoomScore();
}

void URent::SetRentTimer(float Timer)
{
	RentTimer = Timer;
}