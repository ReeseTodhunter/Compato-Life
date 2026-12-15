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
	RentTimer = FMath::RandRange(DefaultRentTimer.X, DefaultRentTimer.Y);
	
}

// Called every frame
void URent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!IsValid(ParentBlock->GetPato()))
		return;

	if (RentTimer < 0)
		DisplayRent();
	else
		RentTimer -= DeltaTime;
}

void URent::DisplayRent()
{
	if (!IsValid(ParentBlock) || ParentBlock->GetBlockStatusActive())
		return;

	APato* Pato = ParentBlock->GetPato();
	if (!IsValid(Pato))
		return;

	EPatoState PatoState = Pato->GetPatoState();
	if (PatoState != EPatoState::IDLE)
		return;

	Pato->SetPatoState(EPatoState::RENT);
	
	ParentBlock->UpdateBlockStatusMesh(EBlockStatus::Rent);
	ParentBlock->ToggleBlockStatus();
}

float URent::GetCurrentRent(bool ReturnBaseRent)
{
	ParentBlock = Cast<ABlock>(GetOwner());

	if (!IsValid(ParentBlock) || !IsValid(ParentBlock->GetPato()))
		return 0.0f;

	APato* Pato = ParentBlock->GetPato();
	Happiness = Pato->GetPatoNeeds()->GetHappiness();
	
	RentTimer = FMath::RandRange(DefaultRentTimer.X, DefaultRentTimer.Y);

	if (ReturnBaseRent)
		return BaseRent;
	else
		return (BaseRent * (1.0f + (Happiness / 100.0f)));
}

void URent::SetRentTimer(float Timer)
{
	RentTimer = Timer;
}

void URent::SetRent(float RoomScore)
{
	BaseRent = DefaultBaseRent * (1.0f + RoomScore / 100.0f);
}


void URent::ResetRent()
{
	RentTimer = FMath::RandRange(DefaultRentTimer.X, DefaultRentTimer.Y);;
	SetRent(0);
}