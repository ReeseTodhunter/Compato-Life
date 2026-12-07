// Fill out your copyright notice in the Description page of Project Settings.


#include "OutsideWaypoint.h"

#include "Components/DrawSphereComponent.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
AOutsideWaypoint::AOutsideWaypoint()
{
	//Setup the scene root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	//Setup the Mesh for Interactible Waypoints
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Interactable Mesh"));
	Mesh->SetupAttachment(Root);

#if WITH_EDITORONLY_DATA
	//Setup the waypoint radius visualiser
	RadiusVisualiser = CreateEditorOnlyDefaultSubobject<UDrawSphereComponent>(TEXT("Radius Visualiser"));

	if (RadiusVisualiser)
	{
		RadiusVisualiser->SetupAttachment(Root);
		RadiusVisualiser->SetSphereRadius(WaypointRadius);
		RadiusVisualiser->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		RadiusVisualiser->SetGenerateOverlapEvents(false);
		RadiusVisualiser->SetHiddenInGame(true);
		RadiusVisualiser->ShapeColor = FColor::Green;
	}
#endif
}

void AOutsideWaypoint::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

#if WITH_EDITORONLY_DATA
	//Update the radius visualiser to match the waypoint radius
	if (IsValid(RadiusVisualiser))
	{
		RadiusVisualiser->SetSphereRadius(WaypointRadius);
	}
#endif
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

	return AvailableWaypoints[FMath::RandRange(0, AvailableWaypoints.Num() - 1)];
}

FVector AOutsideWaypoint::GetPositionInWaypoint() const
{
	//Generate a random position within the waypoint radius
	const FVector2D RandomOffset = FMath::RandPointInCircle(WaypointRadius);

	return GetActorLocation() + FVector(RandomOffset.X, RandomOffset.Y, 0.0f);
}

UAnimSequence* AOutsideWaypoint::GetWaypointAnimation() const
{
	return InteractionAnimation;
}

FTransform AOutsideWaypoint::GetWaypointTransform() const
{
	return InteractionTransform;
}

EOutsideWaypointType AOutsideWaypoint::GetWaypointType() const
{
	return WaypointType;
}

void AOutsideWaypoint::SetOccupied(bool IsOccupied)
{
	Occupied = IsOccupied;
}

bool AOutsideWaypoint::GetOccupied() const
{
	return Occupied;
}