// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "WaypointComponent.generated.h"

//Setup enum
UENUM(BlueprintType)
enum class EWaypointType : uint8
{
	LIVING_ROOM,
	KITCHEN,
	BEDROOM,
	DOOR,
	TRANSITION
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class COMPATOLIFE_API UWaypointComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UWaypointComponent();

#if WITH_EDITOR
	virtual bool ShouldTickIfViewportsOnly() const override
	{
		return true;
	}
#endif

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Waypoints")
	TArray<TObjectPtr<UWaypointComponent>> ConnectedWaypoints = {};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Waypoints", meta = (ClampMin = "0.0"))
	float Radius = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Waypoints", meta = (ClampMin = "0.0"))
	float InnerRadius = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Waypoints")
	EWaypointType WaypointType = EWaypointType::TRANSITION;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	//====================================================================
	//==========================Public functions==========================
	//====================================================================

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	void VisualiseWaypoint() const;

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	TArray<UWaypointComponent*> GetConnectedWaypoints() const;

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	void AddConnectedWaypoints(UWaypointComponent* Waypoint);

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	void SetConnectedWaypoints(TArray<UWaypointComponent*> WaypointList);

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	float GetRadius() const;

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	float GetInnerRadius() const;

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	EWaypointType GetWaypointType() const;
};
