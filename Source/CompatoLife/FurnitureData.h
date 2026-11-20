// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "ItemTypes.h"
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "FurnitureData.generated.h"

/**
 * 
 */
UCLASS()
class COMPATOLIFE_API UFurnitureData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "Furniture")
	UStaticMesh* GetModel() const { return Model; }

	UFUNCTION(BlueprintPure, Category = "Furniture")
	FVector GetOffset() const { return Offset; }

	UFUNCTION(BlueprintPure, Category = "Furniture")
	EFurnitureType GetFurnitureType() const { return FurnitureType; }

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	TObjectPtr<UAnimSequence> InteractionAnimation = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	TObjectPtr<UStaticMesh> Model = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	FVector Offset;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	FTransform InteractionTransform;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	EFurnitureType FurnitureType = EFurnitureType::Box;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	float CashAmountGain = 0.0f;
};
