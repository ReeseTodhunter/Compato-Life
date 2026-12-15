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
class AGridManager;
class APatoManager;
class AGeneratorMinigame;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCompatoGameplayReady);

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
		int32 CurrentCash = 250;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
		int32 TotalEarnedCash = 0;

		UPROPERTY()
		UCashWidget* CashWidget;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level|Cash")
		TSubclassOf<UCashWidget> CashWidgetClass;

		UPROPERTY()
		TObjectPtr<UCompatoSaveGame> CurrentSave = nullptr;

		UPROPERTY(BlueprintReadOnly, Category = "Level")
		bool IsGameplayStarted = false;

		UPROPERTY(BlueprintReadOnly, Category = "Level")
		bool IsGameplayReady = false;

		UPROPERTY(BlueprintAssignable, Category = "Level")
		FOnCompatoGameplayReady OnGameplayReady;

		UPROPERTY()
		TArray<TSoftObjectPtr<UItemDefinition>> PurchasedFurniture;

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
		bool SaveGame(int32 SlotIndex);

		UFUNCTION(BlueprintCallable, Category = "Save")
		bool LoadGame(int32 SlotIndex);

		UFUNCTION(BlueprintCallable, Category = "Save")
		bool DoesSlotExist(int32 SlotIndex) const;

		UFUNCTION(BlueprintCallable, Category = "Save")
		bool DeleteSave(int32 SlotIndex);

		UFUNCTION()
		UCompatoSaveGame* GetCurrentSave() const { return CurrentSave; }

		UFUNCTION(BlueprintCallable, Category = "Save")
		void StartNewGame();

		UFUNCTION()
		void RegisterGameplayActor(AActor* Actor);

		UFUNCTION()
		void ReturnToMainMenu();

	private:

		UFUNCTION()
		bool IsValidSlot(int32 SlotIndex) const;

		UFUNCTION()
		FString GetSlotName(int32 SlotIndex) const;

		UPROPERTY()
		TWeakObjectPtr<AGridManager> ReadyGrid;
		
		UPROPERTY()
		TWeakObjectPtr<APatoManager> ReadyPatos;
		
		UPROPERTY()
		TWeakObjectPtr<AGeneratorMinigame> ReadyGenerator;
		
		UPROPERTY()
		bool IsStartQueued = false;
		
		UPROPERTY()
		bool CanSaveWorld = false;

		UFUNCTION()
		void ResetGameplayStart();

		UFUNCTION()
		void TryStartGameplay();

		UFUNCTION()
		void FinishGameplayStart();

		UFUNCTION()
		bool AreGameplayActorsReady() const;

};
