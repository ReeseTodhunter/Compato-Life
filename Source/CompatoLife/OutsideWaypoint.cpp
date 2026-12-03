// Fill out your copyright notice in the Description page of Project Settings.


#include "OutsideWaypoint.h"

// Sets default values
AOutsideWaypoint::AOutsideWaypoint()
{
	//Setup the scene root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
}

AOutsideWaypoint* AOutsideWaypoint::GetNextWaypoint(AOutsideWaypoint* PreviousWaypoint) const
{
	TArray<TObjectPtr<AOutsideWaypoint>> AvailableWaypoints = ConnectedWaypoints;

	if (AvailableWaypoints.Contains(PreviousWaypoint))
	{
		AvailableWaypoints.Remove(PreviousWaypoint);
	}

	if (AvailableWaypoints.Num() < 1)
	{
		if (!IsValid(PreviousWaypoint))
		{
			return nullptr;
		}
		return PreviousWaypoint;
	}

	return AvailableWaypoints[FMath::RandRange(0, AvailableWaypoints.Num())];
}