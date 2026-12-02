// Fill out your copyright notice in the Description page of Project Settings.


#include "WaypointComponent.h"

// Sets default values for this component's properties
UWaypointComponent::UWaypointComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}


// Called when the game starts
void UWaypointComponent::BeginPlay()
{
	Super::BeginPlay();
}


TArray<UWaypointComponent*> UWaypointComponent::GetConnectedWaypoints() const
{
    return ConnectedWaypoints;
}

void UWaypointComponent::AddConnectedWaypoints(UWaypointComponent* Waypoint)
{
    if (IsValid(Waypoint) && Waypoint != this)
    {
        ConnectedWaypoints.AddUnique(Waypoint);
    }
}

void UWaypointComponent::SetConnectedWaypoints(TArray<UWaypointComponent*> WaypointList)
{
    ConnectedWaypoints.Empty();

    for (UWaypointComponent* Waypoint : WaypointList)
    {
        if (IsValid(Waypoint) && Waypoint != this)
        {
            ConnectedWaypoints.Add(Waypoint);
        }
    }
}

float UWaypointComponent::GetRadius() const
{
    return Radius;
}

float UWaypointComponent::GetInnerRadius() const
{
    return InnerRadius;
}

EWaypointType UWaypointComponent::GetWaypointType() const
{
    return WaypointType;
}

void UWaypointComponent::SetWaypointType(EWaypointType Type)
{
    WaypointType = Type;
}

FVector UWaypointComponent::GetRandomWaypointPosition() const
{
    // Generate a random position within the waypoint radius
    const FVector2D RandomOffset = FMath::RandPointInCircle(Radius);

    return FVector(RandomOffset.X, RandomOffset.Y, GetComponentLocation().Z);
}