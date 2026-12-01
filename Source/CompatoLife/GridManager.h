// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "InputAction.h"
#include "ST_GridCell.h"
#include "Block.h"
#include "GridManager.generated.h"

//Forward Declarations
class UConfirmationWidget;
class UCompatoSaveGame;

UCLASS()
class COMPATOLIFE_API AGridManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGridManager();

	//=================================================
	//--------------------VARIABLES--------------------
	//=================================================

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GridManager")
	bool IsBuildMode = false;

	//=================================================
	//--------------------FUCNTIONS--------------------
	//=================================================

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	FIntPoint WorldToGrid(FVector WorldPos);

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	FVector GridToWorld(FIntPoint GridPos);

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	ABlock* GetBlockAtPos(FIntPoint Coordinates) const;

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	bool IsBlockPlaceable(FIntPoint Coordinates) const;

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	bool IsGridSpaceOccupied(FIntPoint Coordinates) const;

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	void AddBlockAtCell(FIntPoint Coordinates);

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	void SwapBlocks(ABlock* A, ABlock* B);

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	bool SwapBlockEmpty(ABlock* A, FIntPoint Destination);

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	void UpdateBlockLocation(ABlock* Block);

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	bool CheckHasReachedGround(ABlock* CurrentBlock, ABlock* RemovedBlock, TSet<ABlock*>& VisitedBlocks);
	
	UFUNCTION(BlueprintCallable, Category = "GridManager")
	bool GetMousePlaneIntersection(const FVector& PlanePoint, FVector& OutIntersection);

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	FVector GetInteractionPlane() const;

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	bool GetIsBuildMode() const { return IsBuildMode; };

	UFUNCTION()
	void RefreshDraggingBlockVisual();

	UFUNCTION()
	void OnLeftClickStarted();

	UFUNCTION()
	void OnLeftClickCompleted();

	UFUNCTION()
	void SetRandomColor(ABlock* Block);

	UFUNCTION()
	bool AttemptBuyBlock(ABlock* Block);

	UFUNCTION()
	void SetBlockCost(int32 NewCost);

	UFUNCTION()
	void RemoveConfirmationWidget();
	
	UFUNCTION()
	void UpdateBuyableBlocks(ABlock* Block);

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	TMap<FIntPoint, ABlock*> GetListOfBlocks() const { return Blocks; };

	UFUNCTION()
	TArray<FIntPoint> GetStartBlocks() const { return StartBlocks; };

	UFUNCTION()
	ABlock* GetBlockAtID(int32 ID);

	UFUNCTION()
	void GridSaveData(UCompatoSaveGame* Save);

	UFUNCTION()
	void RestoreSavedBlocks(UCompatoSaveGame* Save);

	UFUNCTION()
	bool InitializeBuilding(UCompatoSaveGame* Save);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//=================================================
	//--------------------VARIABLES--------------------
	//=================================================

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GridManager")
	TSubclassOf<ABlock> BlockClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GridManager")
	TMap<FIntPoint, ABlock*> Blocks;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GridManager")
	TArray<UMaterialInterface*> Materials;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GridManager")
	float CellSize = 200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GridManager")
	FIntPoint MinMaxGridWidth = FIntPoint(5, 9); // Always make sure the Min and Max GridWidth are the same type (Odd / Even)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GridManager")
	float PlaneOffset = 100.0f;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_LeftClick;

	UPROPERTY()
	ABlock* SelectedBlock = nullptr;

	UPROPERTY()
	int32 NextBlockID = 0;

	UPROPERTY()
	bool IsDragging = false;

	UPROPERTY()
	APlayerController* PC;

	UPROPERTY()
	FVector OriginalLocation = FVector::ZeroVector;
	
	UPROPERTY()
	FVector DragOffset = FVector::ZeroVector;

	UPROPERTY()
	int32 BlockCost = 500;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GridManager")
	TArray<FIntPoint> StartBlocks;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GridManager")
	TSubclassOf<UConfirmationWidget> ConfirmationWidgetClass;
	
	UPROPERTY()
	UConfirmationWidget* ConfirmationWidget;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
