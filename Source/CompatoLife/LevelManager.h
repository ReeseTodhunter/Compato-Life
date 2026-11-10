// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ItemDefinition.h"
#include "EggLootBox.h"
#include "LevelManager.generated.h"

//Forward Declarations
class UInventory;

UCLASS()
class COMPATOLIFE_API ULevelManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
	public:

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
		TObjectPtr<UInventory> InventoryRef = nullptr;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
		TArray<TObjectPtr<UItemDefinition>> GlobalLootPool;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
		TArray<TObjectPtr<UItemDefinition>> CurrentLootPool;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
		TSubclassOf<AEggLootBox> EggLootBoxClass;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
		int32 CurrentLevel = 1;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
		int32 CurrentLevelThreshold = 100;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
		int32 CurrentSocialScore = 0;

		UFUNCTION(BlueprintCallable, Category = "Level")
		void StartGameplay(UInventory* PlayerInventory);

		UFUNCTION(BlueprintCallable, Category = "Level")
		void AddSocialScore(int32 XP);

		UFUNCTION(BlueprintCallable, Category = "Level")
		int32 CalculateLevelThreshold(int32 PrevLevel);

		UFUNCTION(BlueprintCallable, Category = "Loot")
		void UpdateLootPool(int32 NumberOfItemsToAdd);

		UFUNCTION(BlueprintCallable, Category = "Loot")
		void ItemSpin();

};
