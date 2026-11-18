// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ItemTypes.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture2D.h"
#include "Materials/MaterialInterface.h"
#include "ItemDefinition.generated.h"

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class COMPATOLIFE_API UItemDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

	public:
		UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
		FName ItemName;

		UFUNCTION(BlueprintPure, Category = "Item")
		bool IsConsumable() const {	return ItemType == EItemType::Food;	}
		
		UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item", meta = (EditCondition = "ItemType == EItemType::Furniture", EditConditionHides))
		TObjectPtr<UStaticMesh> ItemModel = nullptr;

		UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
		TObjectPtr<UTexture2D> ItemTexture = nullptr;
		
		UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
		TArray<TObjectPtr<UMaterialInterface>> ItemMaterialOverrides;

		UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
		EItemType ItemType;

		UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item", meta = (EditCondition = "ItemType == EItemType::Furniture", EditConditionHides))
		EFurnitureType FurnitureType;

		UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item", meta = (EditCondition = "ItemType == EItemType::Furniture", EditConditionHides))
		TMap <EBuildingStats, int32> StatScore;

		UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
		int32 MaxStackSize = 64;

		UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
		int32 ItemCost = 25;
};