// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "ItemTypes.h"
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "FurnitureData.generated.h"

//Forward Declarations
class UItemDefinition;

UCLASS()
class COMPATOLIFE_API UFurnitureData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	//====================================================================
	//===============================Getters==============================
	//====================================================================

	UFUNCTION(BlueprintPure, Category = "Furniture")
	UStaticMesh* GetModel() const { return Model; }

	UFUNCTION(BlueprintPure, Category = "Furniture")
	FTransform GetFurnitureTransform() const { return FurnitureTransform; }

	UFUNCTION(BlueprintPure, Category = "Furniture")
	EFurnitureType GetFurnitureType() const { return FurnitureType; }

	UFUNCTION(BlueprintPure, Category = "Furniture")
	FTransform GetInteractionTransform() const { return InteractionTransform; }

	UFUNCTION(BlueprintPure, Category = "Furniture")
	UAnimSequence* GetInteractionAnimation() const { return InteractionAnimation; }

	UFUNCTION(BlueprintPure, Category = "Furniture")
	float GetFurnitureScore() const { return FurnitureScore; }

	UFUNCTION(BlueprintPure, Category = "Furniture")
	TArray<UMaterialInterface*> GetFurnitureMaterials() const { return FurnitureMaterials; }

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	TObjectPtr<UStaticMesh> Model = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	FTransform FurnitureTransform;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	EFurnitureType FurnitureType = EFurnitureType::Box;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	TArray<TObjectPtr<UMaterialInterface>> FurnitureMaterials;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	FTransform InteractionTransform;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	TObjectPtr<UAnimSequence> InteractionAnimation = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	int32 FurnitureScore = 0.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture|Inventory Item")
	TObjectPtr<UItemDefinition> InventoryItem = nullptr;
};
