// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Block.generated.h"

//Forward declaration
class USceneComponent;
class UStaticMeshComponent;
class APato;
class AGridManager;
class AWaypoint;
class UBreakerMinigame;

UCLASS()
class COMPATOLIFE_API ABlock : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABlock();

	//====================================================================
	//==========================Public functions==========================
	//====================================================================

	UFUNCTION(BlueprintCallable, Category = "Block|Pato")
	APato* GetPato() const;

	UFUNCTION(BlueprintCallable, Category = "Block|Neighbour")
	TArray<ABlock*> FindNeighbours();

	UFUNCTION(BlueprintCallable, Category = "Block|Pato")
	FVector GetRandomPositionInBlock() const;

	UFUNCTION(BlueprintCallable, Category = "Block")
	void InitializeBlock(int32 InBlockID, FIntPoint InGridPos, AGridManager* InGridManager);

	UFUNCTION(BlueprintCallable, Category = "Block|Grid")
	FIntPoint GetGridPos() const { return GridPos; }

	UFUNCTION(BlueprintCallable, Category = "Block|Grid")
	void SetGridPos(FIntPoint NewGridPos) { GridPos = NewGridPos; }

	UFUNCTION(BlueprintCallable, Category = "Block|Neighbour")
	TArray<ABlock*> GetNeighbours() const;

	UStaticMeshComponent* GetBlockMesh() const { return BlockMesh; }

	UFUNCTION(BlueprintCallable, Category = "Block|Pato")
	FVector GetExitPosition() const;

	UFUNCTION(BlueprintCallable, Category = "Block|Pato")
	void AddPatoToBlock(APato* NewPato);

	UFUNCTION(BlueprintCallable, Category = "Block|Waypoint")
	AWaypoint* GetRandomWaypoint(AWaypoint* CurrentWaypoint = nullptr) const;

	UFUNCTION(BlueprintCallable, Category = "Block|Waypoint")
	FVector GetRandomWaypointPosition(AWaypoint* TargetWaypoint) const;

	UFUNCTION(BlueprintCallable, Category = "Block|Waypoint")
	FVector GetRandomWaypointInnerPosition(AWaypoint* TargetWaypoint) const;

	UFUNCTION(BlueprintCallable, Category = "Block|Waypoint")
	AWaypoint* GetDoorWaypoint() const;

	UFUNCTION(BlueprintCallable, Category = "Block|Waypoint")
	TArray<AWaypoint*> GetWaypointPath(AWaypoint* StartWaypoint, AWaypoint* TargetWaypoint) const;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//====================================================================
	//=======================Component Declaration========================
	//====================================================================
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> DoorPosition;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BlockMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBreakerMinigame> Breaker;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BreakerBoardMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TArray<TObjectPtr<UStaticMeshComponent>> BreakerSwitchMesh;

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Grid")
	int32 BlockID = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Grid")
	FIntPoint GridPos = FIntPoint(0, 0);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Grid")
	bool IsSelected = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Grid")
	TObjectPtr<AGridManager> GridManager = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Pato")
	TObjectPtr<APato> Pato = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Neighbours")
	TArray<TObjectPtr<ABlock>> NeighbouringBlocks;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Neighbours")
	TArray<FIntPoint> NeighbourOffsets;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Pato")
	float FloorOffset = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Pato")
	FVector ExitPos = FVector(0.0f, 0.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Pato")
	FVector2D RoomUpperBounds = FVector2D(0.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Pato")
	FVector2D RoomLowerBounds = FVector2D(0.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Waypoint")
	TArray<TObjectPtr<AWaypoint>> Waypoints = {};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Minigame")
	bool StartMinigame = false;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
