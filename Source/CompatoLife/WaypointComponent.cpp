// Fill out your copyright notice in the Description page of Project Settings.


#include "WaypointComponent.h"

#include "DrawDebugHelpers.h"
#include "Engine/World.h"

// Sets default values for this component's properties
UWaypointComponent::UWaypointComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void UWaypointComponent::BeginPlay()
{
	Super::BeginPlay();
}


// Called every frame
void UWaypointComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

#if WITH_EDITOR
	// Only draw in the editor world, outside gameplay.
	if (GetWorld() && GetWorld()->WorldType == EWorldType::Editor)
	{
		VisualiseWaypoint();
	}
#endif
}

void UWaypointComponent::VisualiseWaypoint() const
{
#if WITH_EDITOR
    if (!GetWorld())
    {
        return;
    }

    const FVector Position = GetComponentLocation();

    // Outer wireframe sphere: waypoint radius.
    DrawDebugSphere(
        GetWorld(),
        Position,
        Radius,
        24,
        FColor::Cyan,
        false,   // Not persistent.
        -1.0f,   // Draw for this frame.
        0,
        1.0f     // Line thickness.
    );

    // Small wireframe sphere: exact waypoint location.
    DrawDebugSphere(
        GetWorld(),
        Position,
        5.0f,
        12,
        FColor::Yellow,
        false,
        -1.0f,
        0,
        1.5f
    );

    for (UWaypointComponent* Waypoint : ConnectedWaypoints)
    {
        if (IsValid(Waypoint))
            DrawDebugLine(GetWorld(), Position, Waypoint->GetComponentLocation(), FColor::Red, false, -1.0f, 0, 5.0f);
    }
#endif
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