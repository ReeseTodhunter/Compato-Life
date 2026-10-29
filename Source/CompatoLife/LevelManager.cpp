// Fill out your copyright notice in the Description page of Project Settings.


#include "LevelManager.h"
#include "Inventory.h"
#include "EggLootBox.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"

void ULevelManager::StartGameplay(UInventory* PlayerInventory)
{
    InventoryRef = PlayerInventory;
}

void ULevelManager::AddSocialScore(int32 XP)
{
    CurrentSocialScore += XP;

    if (CurrentLevelThreshold <= CurrentSocialScore)
    {
        CurrentLevelThreshold = CalculateLevelThreshold(CurrentLevel);
        UpdateLootPool(5);
        ItemSpin();
    }
}

int32 ULevelManager::CalculateLevelThreshold(int32 PrevLevel)
{
    ++CurrentLevel;

    CurrentSocialScore = 0;

    if (CurrentLevel < 10)
        return 100;
    else if (CurrentLevel < 30)
        return 250;
    else if (CurrentLevel < 50)
        return 500;
    else
        return 1000;
}

void ULevelManager::UpdateLootPool(int32 NumberOfItemsToAdd)
{
    if (GlobalLootPool.IsEmpty() || NumberOfItemsToAdd <= 0)
    {
        return;
    }

    const int32 ItemsToAdd = FMath::Min(NumberOfItemsToAdd, GlobalLootPool.Num());

    for (int32 i = 0; i < ItemsToAdd; ++i)
    {
        if (GlobalLootPool.IsEmpty())
        {
            break;
        }

        const int32 RandomIndex = FMath::RandRange(0, GlobalLootPool.Num() - 1);

        UItemDefinition* SelectedItem = GlobalLootPool[RandomIndex];

        if (IsValid(SelectedItem))
        {
            CurrentLootPool.Add(SelectedItem);
        }

        // Remove the selected item so it cannot be selected again
        // during this update.
        GlobalLootPool.RemoveAt(RandomIndex);
    }
}

void ULevelManager::ItemSpin()
{

    if (!IsValid(InventoryRef))
    {
        APawn* TestPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

        if (!IsValid(TestPawn))
            return;

        InventoryRef = TestPawn->FindComponentByClass<UInventory>();
    }

    if (!IsValid(InventoryRef) || CurrentLootPool.IsEmpty())
        return;

    const int32 RandomIndex = FMath::RandRange(0, CurrentLootPool.Num() - 1);
    UItemDefinition* SelectedItem = CurrentLootPool[RandomIndex]; 
    FVector SpawnLocation = FVector(FMath::RandRange(-200, 200), -200.0f, 1000.0f);

    AEggLootBox* SpawnedEgg = GetWorld()->SpawnActor<AEggLootBox>(EggLootBoxClass, SpawnLocation, FRotator::ZeroRotator);

    if (IsValid(SpawnedEgg))
        SpawnedEgg->InitializeEgg(SelectedItem);

    InventoryRef->AddToInventory(SelectedItem);

    CurrentLootPool.RemoveAt(RandomIndex);
}