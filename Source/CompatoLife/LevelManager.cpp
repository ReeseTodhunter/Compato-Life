// Fill out your copyright notice in the Description page of Project Settings.


#include "LevelManager.h"

#include "Inventory.h"
#include "EggLootBox.h"
#include "CashWidget.h"

#include "CompatoSaveGame.h"
#include "GridManager.h"
#include "PatoManager.h"

#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"

void ULevelManager::StartGameplay(UInventory* PlayerInventory, TSubclassOf<UCashWidget> CashWidgetClassRef)
{
    if(IsValid(CashWidgetClassRef))
        CashWidgetClass = CashWidgetClassRef;

    InventoryRef = PlayerInventory;
    CashWidget = CreateWidget<UCashWidget>(GetWorld(), CashWidgetClass);
    CashWidget->AddToViewport();

    CashWidget->UpdateText(FText::AsNumber(CurrentCash));
}

void ULevelManager::AddCash(int32 CashAmt)
{
    CurrentCash += CashAmt;
    TotalEarnedCash += CashAmt;

    CashWidget->UpdateText(FText::AsNumber(CurrentCash));

    if (CurrentLevelThreshold <= TotalEarnedCash)
    {
        CurrentLevelThreshold = CalculateLevelThreshold(CurrentLevel);
        //UpdateLootPool(5);
        //DropLootBox();
    }
}

void ULevelManager::RemoveCash(int32 CashAmt)
{
    CurrentCash -= CashAmt;
    CashWidget->UpdateText(FText::AsNumber(CurrentCash));
}

int32 ULevelManager::CalculateLevelThreshold(int32 PrevLevel)
{
    ++CurrentLevel;

    if (CurrentLevel < 10)
        return TotalEarnedCash + 1000;
    else if (CurrentLevel < 30)
        return TotalEarnedCash + 2500;
    else if (CurrentLevel < 50)
        return TotalEarnedCash + 5000;
    else
        return TotalEarnedCash + 7500;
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

void ULevelManager::DropLootBox()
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
}

void ULevelManager::SaveGame()
{
    CurrentSave = Cast<UCompatoSaveGame>(UGameplayStatics::CreateSaveGameObject(UCompatoSaveGame::StaticClass()));

    if (!IsValid(CurrentSave))
        return;

    CurrentSave->CurrentLevel = CurrentLevel;
    CurrentSave->CurrentLevelThreshold = CurrentLevelThreshold;
    CurrentSave->CurrentCash = CurrentCash;
    CurrentSave->TotalEarnedCash = TotalEarnedCash;

    AGridManager* GridManager = Cast<AGridManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AGridManager::StaticClass()));

    if (IsValid(GridManager))
        GridManager->GridSaveData(CurrentSave);

    APatoManager* PatoManager = Cast<APatoManager>(UGameplayStatics::GetActorOfClass(GetWorld(), APatoManager::StaticClass()));

    if (IsValid(PatoManager))
        PatoManager->PatoSaveData(CurrentSave);

    UGameplayStatics::SaveGameToSlot(CurrentSave, TEXT("CompatoSlot"), 0);
}

bool ULevelManager::LoadGame()
{
    if (!UGameplayStatics::DoesSaveGameExist(TEXT("CompatoSlot"), 0))
        return false;

    CurrentSave = Cast<UCompatoSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("CompatoSlot"), 0));

    if (!IsValid(CurrentSave))
        return false;

    CurrentLevel = CurrentSave->CurrentLevel;
    CurrentLevelThreshold = CurrentSave->CurrentLevelThreshold;
    CurrentCash = CurrentSave->CurrentCash;
    TotalEarnedCash = CurrentSave->TotalEarnedCash;

    return true;
}

void ULevelManager::StartNewGame()
{
    CurrentSave = nullptr;

    CurrentLevel = 1;
    CurrentLevelThreshold = 1000;
    CurrentCash = 0;
    TotalEarnedCash = 0;
}