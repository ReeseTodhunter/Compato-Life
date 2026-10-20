// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ST_GridCell.h"
#include "Block.h"
#include "GridManager.generated.h"

UCLASS()
class COMPATOLIFE_API AGridManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGridManager();

	//=================================================
	//--------------------FUCNTIONS--------------------
	//=================================================

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	FIntPoint WorldToGrid(FVector WorldPos);

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	FVector GridToWorld(FIntPoint GridPos);

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	int32 FindCellIndex(FIntPoint Coordinates) const;

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	AActor* GetBlockAtPos(FIntPoint Coordinates) const;

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	bool IsBlockPlaceable(FIntPoint Coordinates) const;

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	void AddBlockAtCell(FIntPoint Coordinates);

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	void SwapBlocks(ABlock* A, ABlock* B);

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	void SwapBlockEmpty(ABlock* A, FIntPoint Destination);

	UFUNCTION(BlueprintCallable, Category = "GridManager")
	void UpdateBlockLocation(ABlock* Block);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


	//=================================================
	//--------------------VARIABLES--------------------
	//=================================================

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GridManager")
	TSubclassOf<ABlock> BlockClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GridManager")
	TArray<UMaterialInterface*> Materials;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GridManager")
	float CellSize = 200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GridManager")
	TArray<FST_GridCell> GridCells;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GridManager")
	FIntPoint MinMaxGridWidth = FIntPoint(5, 9); // Always make sure the Min and Max GridWidth are the same type (Odd / Even)

	int32 NextBlockID = 0;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
