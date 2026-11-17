// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory.h"

// Sets default values for this component's properties
UInventory::UInventory()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UInventory::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UInventory::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UInventory::AddToInventory(UItemDefinition* ItemDefinition, int32 Quantity)
{
	
	if (ItemDefinition == nullptr || Quantity <= 0)
		return;

	const int32 MaxStackSize = FMath::Max(1, ItemDefinition->MaxStackSize);

	//Checks if there is already an item in the inventory
	for (FInventoryItem& Item : Items)
	{
		if (Item.ItemDefinition == ItemDefinition && Item.Quantity < MaxStackSize)
		{
			const int32 SpaceAvailable = MaxStackSize - Item.Quantity;
			const int32 AmountToAdd = FMath::Min(Quantity, SpaceAvailable);
			Item.Quantity += AmountToAdd;
			Quantity -= AmountToAdd;
			
			if(Quantity <= 0)
				return;
		}
	}

	//If the items isnt in inventory adds it
	while (Quantity > 0)
	{
		FInventoryItem NewItem;
		NewItem.ItemDefinition = ItemDefinition;
		NewItem.Quantity = FMath::Min(Quantity, MaxStackSize);
		Items.Add(NewItem);
		Quantity -= NewItem.Quantity;
	}
}

void UInventory::RemoveFromInventory(UItemDefinition* ItemDefinition)
{
	if (ItemDefinition == nullptr || !ItemDefinition->IsConsumable())
		return;

	for (int32 i = Items.Num() - 1; i >= 0; i--)
	{
		if (Items[i].ItemDefinition == ItemDefinition)
		{
			
			Items[i].Quantity --;

			if (Items[i].Quantity <= 0)
				Items.RemoveAt(i);

			return;
		}
	}
}

