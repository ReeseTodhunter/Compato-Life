// Fill out your copyright notice in the Description page of Project Settings.


#include "Waypoint.h"

#include "DrawDebugHelpers.h"
#include "Engine/World.h"

// Sets default values
AWaypoint::AWaypoint()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Setup the waypoint's root component
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
}

// Called when the game starts or when spawned
void AWaypoint::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWaypoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

#if WITH_EDITOR
	// Only draw in the editor world, outside gameplay.
	if (GetWorld() && GetWorld()->WorldType == EWorldType::Editor)
	{
		VisualiseWaypoint();
	}
#endif
}

void AWaypoint::VisualiseWaypoint() const
{
#if WITH_EDITOR
    if (!GetWorld())
    {
        return;
    }

    const FVector Position = GetActorLocation();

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

    for (AWaypoint* Waypoint : ConnectedWaypoints)
    {
        if(IsValid(Waypoint))
            DrawDebugLine(GetWorld(), Position, Waypoint->GetActorLocation(), FColor::Red, false, -1.0f, 0, 5.0f);
    }
#endif
}

TArray<AWaypoint*> AWaypoint::GetConnectedWaypoints() const
{
    return ConnectedWaypoints;
}

void AWaypoint::AddConnectedWaypoints(AWaypoint* Waypoint)
{
    if (IsValid(Waypoint) && Waypoint != this)
    {
        ConnectedWaypoints.AddUnique(Waypoint);
    }
}

void AWaypoint::SetConnectedWaypoints(TArray<AWaypoint*> WaypointList)
{
    ConnectedWaypoints.Empty();

    for (AWaypoint* Waypoint : WaypointList)
    {
        if (IsValid(Waypoint) && Waypoint != this)
        {
            ConnectedWaypoints.Add(Waypoint);
        }
    }
}

float AWaypoint::GetRadius() const
{
    return Radius;
}

float AWaypoint::GetInnerRadius() const
{
    return InnerRadius;
}

EWaypointLocation AWaypoint::GetWaypointType() const
{
    return WaypointType;
}