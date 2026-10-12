#pragma once

#include "CoreMinimal.h"
#include "ItemDefinition.h"
#include "InventoryItem.generated.h"

USTRUCT(BlueprintType)
struct FInventoryItem
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Inventory")
	TObjectPtr<UItemDefinition> ItemDefinition = nullptr;

	UPROPERTY(EditAnywhere, Category = "Inventory")
	int32 Quantity = 0;

};