// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Waypoint.generated.h"

//Setup enum
UENUM(BlueprintType)
enum class EWaypointLocation : uint8
{
	LIVING_ROOM,
	KITCHEN,
	BEDROOM,
	DOOR,
	TRANSITION
};

UCLASS()
class COMPATOLIFE_API AWaypoint : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWaypoint();

#if WITH_EDITOR
	virtual bool ShouldTickIfViewportsOnly() const override
	{
		return true;
	}
#endif

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//====================================================================
	//=======================Component Declaration========================
	//====================================================================

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Waypoints")
	TArray<TObjectPtr<AWaypoint>> ConnectedWaypoints = {};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Waypoints", meta = (ClampMin = "0.0"))
	float Radius = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Waypoints", meta = (ClampMin = "0.0"))
	float InnerRadius = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Waypoints")
	EWaypointLocation WaypointType = EWaypointLocation::TRANSITION;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//====================================================================
	//==========================Public functions==========================
	//====================================================================

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	void VisualiseWaypoint() const;

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	TArray<AWaypoint*> GetConnectedWaypoints() const;

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	void AddConnectedWaypoints(AWaypoint* Waypoint);

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	void SetConnectedWaypoints(TArray<AWaypoint*> WaypointList);

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	float GetRadius() const;

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	float GetInnerRadius() const;

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	EWaypointLocation GetWaypointType() const;
};
