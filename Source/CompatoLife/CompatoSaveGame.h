// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Block.h"
#include "Pato.h"
#include "FurnitureData.h"
#include "ItemDefinition.h"

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "CompatoSaveGame.generated.h"


USTRUCT()
struct FSavedBlock
{
	GENERATED_BODY()

	UPROPERTY(SaveGame)
	int32 BlockID = 0;

	UPROPERTY(SaveGame)
	FIntPoint GridPos = FIntPoint::ZeroValue;

	UPROPERTY(SaveGame)
	bool IsOwned = false;

	UPROPERTY(SaveGame)
	EBlockStatus CurrentBlockStatus = EBlockStatus::None;

	UPROPERTY(SaveGame)
	bool BlockStatusActive = false;

	UPROPERTY(SaveGame)
	EMinigameType ActiveMinigame = EMinigameType::None;

	UPROPERTY(SaveGame)
	float TimeTillMinigame = 0.0f;

	UPROPERTY(SaveGame)
	bool LightIsOn = false;

	UPROPERTY(SaveGame)
	TArray<TSoftObjectPtr<UFurnitureData>> FurnitureSlots;

	UPROPERTY(SaveGame)
	TSoftObjectPtr<UMaterialInterface> Wallpaper;

	UPROPERTY(SaveGame)
	float RentTimer = 0.0f;
};

USTRUCT()
struct FSavedPato
{
	GENERATED_BODY()

	UPROPERTY(SaveGame)
	FString PatoName;

	UPROPERTY(SaveGame)
	int32 PatoID;

	UPROPERTY(SaveGame)
	int32 PatoColorID;

	UPROPERTY(SaveGame)
	int32 PatoEyeID;

	UPROPERTY(SaveGame)
	EPatoState PatoState;

	// Pato Stats
	UPROPERTY(SaveGame)
	int32 Charisma = 0;

	UPROPERTY(SaveGame)
	int32 Creativity = 0;

	UPROPERTY(SaveGame)
	int32 Intelligence = 0;

	UPROPERTY(SaveGame)
	int32 Dexterity = 0;

	UPROPERTY(SaveGame)
	int32 Resilience = 0;

	UPROPERTY(SaveGame)
	TMap<int32, int32> Chemistry;

	// Pato Needs
	UPROPERTY(SaveGame)
	float Hunger = 100.0f;

	UPROPERTY(SaveGame)
	float Boredom = 100.0f;

	UPROPERTY(SaveGame)
	float Social = 100.0f;

	UPROPERTY(SaveGame)
	float Energy = 100.0f;

	UPROPERTY(SaveGame)
	float Happiness = 100.0f;

	//Pato Home
	UPROPERTY(SaveGame)
	int32 HomeBlockID = -1;
};

USTRUCT()
struct FSavedGenerator
{
	GENERATED_BODY()

	UPROPERTY(SaveGame)
	float CurrentTick = 0.0f;

	UPROPERTY(SaveGame)
	bool Fuse1Blown = false;

	UPROPERTY(SaveGame)
	bool Fuse2Blown = false;

	UPROPERTY(SaveGame)
	bool IsActive = false;
};

USTRUCT()
struct FSavedItemStack
{
	GENERATED_BODY()

	UPROPERTY(SaveGame)
	TSoftObjectPtr<UItemDefinition> ItemDefinition;

	UPROPERTY(SaveGame)
	int32 Quantity = 0;
};

USTRUCT()
struct FSavedSettings
{
	GENERATED_BODY()

	UPROPERTY(SaveGame)
	float MasterVolume = 1.0f;

	UPROPERTY(SaveGame)
	float MusicVolume = 1.0f;

	UPROPERTY(SaveGame)
	float SFXVolume = 1.0f;

	UPROPERTY(SaveGame)
	bool TextAnimated = true;
};

UCLASS()
class COMPATOLIFE_API UCompatoSaveGame : public USaveGame
{
	GENERATED_BODY()
	
	public:
	
		//====================================================================
		//=======================Variable Declaration=========================
		//====================================================================

		UPROPERTY(SaveGame)
		int32 CurrentLevel = 1;

		UPROPERTY(SaveGame)
		int32 CurrentLevelThreshold = 1000;

		UPROPERTY(SaveGame)
		int32 CurrentCash = 0;

		UPROPERTY(SaveGame)
		int32 TotalEarnedCash = 0;

		UPROPERTY(SaveGame)
		FSavedGenerator SavedGenerator;

		UPROPERTY(SaveGame)
		int32 BlockCost = 500;

		UPROPERTY(SaveGame)
		TArray<FSavedItemStack> SavedItems;

		UPROPERTY(SaveGame)
		TArray<TSoftObjectPtr<UItemDefinition>> PurchasedFurniture;

		UPROPERTY(SaveGame)
		TArray<FSavedBlock> SavedBlocks;

		UPROPERTY(SaveGame)
		TArray<FSavedPato> SavedPatos;

		UPROPERTY(SaveGame)
		FDateTime LastSavedAt;

		UPROPERTY(SaveGame)
		int32 SaveVersion = 1;

		UPROPERTY(SaveGame)
		FSavedSettings SavedSettings;

};
