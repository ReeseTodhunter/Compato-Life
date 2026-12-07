// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OutsideWaypoint.generated.h"

class UDrawSphereComponent;

UENUM(BlueprintType)
enum class EOutsideWaypointType : uint8
{
	SPAWN,
	TRANSITION,
	INTERACTION,
	REROLL
};

UCLASS()
class COMPATOLIFE_API AOutsideWaypoint : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AOutsideWaypoint();

	virtual void OnConstruction(const FTransform& Transform) override;

	//====================================================================
	//==========================Public functions==========================
	//====================================================================

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	AOutsideWaypoint* GetNextWaypoint(AOutsideWaypoint* PreviousWaypoint = nullptr) const;

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	FVector GetPositionInWaypoint() const;

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	UAnimSequence* GetWaypointAnimation() const;

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	FTransform GetWaypointTransform() const;

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	EOutsideWaypointType GetWaypointType() const;

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	void SetOccupied(bool IsOccupied);

	UFUNCTION(BlueprintCallable, Category = "Waypoint")
	bool GetOccupied() const;

protected:

	//====================================================================
	//=======================Component Declaration========================
	//====================================================================

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (EditCondition = "WaypointType == EOutsideWaypointType::INTERACTION", EditConditionHides))
	TObjectPtr<UStaticMeshComponent> Mesh = nullptr;

#if WITH_EDITORONLY_DATA
	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UDrawSphereComponent> RadiusVisualiser;
#endif

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================

	UPROPERTY(EditAnywhere, Category = "Waypoint")
	TArray<TObjectPtr<AOutsideWaypoint>> ConnectedWaypoints;

	UPROPERTY(EditAnywhere, Category = "Waypoint")
	EOutsideWaypointType WaypointType = EOutsideWaypointType::TRANSITION;

	UPROPERTY(EditAnywhere, Category = "Waypoint")
	float WaypointRadius = 30.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waypoint", meta = (EditCondition = "WaypointType == EOutsideWaypointType::INTERACTION", EditConditionHides))
	TObjectPtr<UAnimSequence> InteractionAnimation = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waypoint", meta = (EditCondition = "WaypointType == EOutsideWaypointType::INTERACTION", EditConditionHides))
	FTransform InteractionTransform;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waypoint", meta = (EditCondition = "WaypointType == EOutsideWaypointType::INTERACTION", EditConditionHides))
	bool Occupied = false;
};
