// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ItemDefinition.h"
#include "EggLootBox.h"
#include "LevelManager.generated.h"

//Forward Declarations
class UInventory;
class UCashWidget;
class UCompatoSaveGame;

UCLASS()
class COMPATOLIFE_API ULevelManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
	public:

		//====================================================================
		//======================Variable Declaration==========================
		//====================================================================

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
		int32 CurrentLevelThreshold = 1000;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level|Cash")
		int32 CurrentCash = 0;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
		int32 TotalEarnedCash = 0;

		UPROPERTY()
		UCashWidget* CashWidget;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level|Cash")
		TSubclassOf<UCashWidget> CashWidgetClass;

		UPROPERTY()
		TObjectPtr<UCompatoSaveGame> CurrentSave = nullptr;

		//====================================================================
		//==========================Public functions==========================
		//====================================================================

		UFUNCTION(BlueprintCallable, Category = "Level")
		void StartGameplay(UInventory* PlayerInventory, TSubclassOf<UCashWidget> CashWidgetClassRef);

		UFUNCTION(BlueprintCallable, Category = "Level")
		void AddCash(int32 CashAmt);

		UFUNCTION()
		void RemoveCash(int32 CashAmt);

		UFUNCTION(BlueprintCallable, Category = "Level")
		int32 GetCurrentCash() const { return CurrentCash; };

		UFUNCTION(BlueprintCallable, Category = "Level")
		int32 CalculateLevelThreshold(int32 PrevLevel);

		UFUNCTION(BlueprintCallable, Category = "Loot")
		void UpdateLootPool(int32 NumberOfItemsToAdd);

		UFUNCTION(BlueprintCallable, Category = "Loot")
		void DropLootBox();

		UFUNCTION(BlueprintCallable, Category = "Save")
		void SaveGame();

		UFUNCTION(BlueprintCallable, Category = "Save")
		bool LoadGame();

		UFUNCTION()
		UCompatoSaveGame* GetCurrentSave() const { return CurrentSave; }

		UFUNCTION()
		void StartNewGame();


};
