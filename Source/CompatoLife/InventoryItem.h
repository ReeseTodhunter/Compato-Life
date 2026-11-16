#pragma once

#include "CoreMinimal.h"
#include "ItemDefinition.h"
#include "InventoryItem.generated.h"

USTRUCT(BlueprintType)
struct FInventoryItem
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "Inventory")
	TObjectPtr<UItemDefinition> ItemDefinition = nullptr;

	UPROPERTY(BlueprintReadWrite, Category = "Inventory")
	bool IsConsumable = false;

	UPROPERTY(BlueprintReadWrite, Category = "Inventory")
	int32 Quantity = 0;

};