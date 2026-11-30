// Fill out your copyright notice in the Description page of Project Settings.


#include "PatoNeeds.h"

#include "Block.h"
#include "ST_PatoStats.h"

// Sets default values for this component's properties
UPatoNeeds::UPatoNeeds()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UPatoNeeds::BeginPlay()
{
	Super::BeginPlay();

	//Setup the initial need amounts
	NeedAmounts.Add(EPatoNeed::Hunger, MAX_NEED);
	NeedAmounts.Add(EPatoNeed::Boredom, MAX_NEED);
	NeedAmounts.Add(EPatoNeed::Social, MAX_NEED);
	NeedAmounts.Add(EPatoNeed::Energy, MAX_NEED);
}


// Called every frame
void UPatoNeeds::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UPatoNeeds::CalculateNeeds(FST_PatoStats PatoStats, ABlock* Block)
{

}

void UPatoNeeds::UpdateNeeds(float DeltaTime) 
{

}

void UPatoNeeds::DecayNeed(float DeltaTime, EPatoNeed Need, float DecayRate = 1)
{

}

void UPatoNeeds::SetNeed(EPatoNeed Need, float Amount)
{

}

float UPatoNeeds::GetNeed(EPatoNeed Need) const
{
	return 0;
}

TMap<EPatoNeed, float> UPatoNeeds::GetNeeds() const
{
	return NeedAmounts;
}