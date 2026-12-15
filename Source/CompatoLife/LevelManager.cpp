// Fill out your copyright notice in the Description page of Project Settings.


#include "LevelManager.h"

#include "Inventory.h"
#include "EggLootBox.h"
#include "CashWidget.h"

#include "CompatoSaveGame.h"
#include "GridManager.h"
#include "PatoManager.h"
#include "GeneratorMinigame.h"
#include "TimerManager.h"

#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"

void ULevelManager::StartGameplay(UInventory* PlayerInventory, TSubclassOf<UCashWidget> CashWidgetClassRef)
{
    if (!IsGameplayStarted || IsGameplayReady || !IsValid(PlayerInventory))
        return;

    InventoryRef = PlayerInventory;
    if (CashWidgetClassRef)
        CashWidgetClass = CashWidgetClassRef;

    TryStartGameplay();
}

//====================================================================
void ULevelManager::RegisterGameplayActor(AActor* Actor)
{
    if (!IsGameplayStarted || IsGameplayReady || !IsValid(Actor))
        return;

    if (AGridManager* Grid = Cast<AGridManager>(Actor))
        ReadyGrid = Grid;
    else if (APatoManager* Patos = Cast<APatoManager>(Actor))
    {
        const bool FirstRegistration = ReadyPatos.Get() != Patos;
        ReadyPatos = Patos;

        if (FirstRegistration && CurrentSave == nullptr)
            Patos->SpawnPato();
    }
    else if (AGeneratorMinigame* Generator = Cast<AGeneratorMinigame>(Actor))
        ReadyGenerator = Generator;

    TryStartGameplay();
}

bool ULevelManager::AreGameplayActorsReady() const
{
    UWorld* World = GetWorld();
    return World && IsValid(InventoryRef) && InventoryRef->GetWorld() == World
        && ReadyGrid.IsValid() && ReadyGrid->GetWorld() == World
        && ReadyPatos.IsValid() && ReadyPatos->GetWorld() == World
        && ReadyGenerator.IsValid() && ReadyGenerator->GetWorld() == World;
}

void ULevelManager::TryStartGameplay()
{
    if (!IsGameplayStarted || IsGameplayReady || IsStartQueued)
        return;

    if (!AreGameplayActorsReady())
    {
        UE_LOG(LogTemp, Display, TEXT("Waiting for gameplay: Inventory=%s Grid=%s Patos=%s Generator=%s"),
            *GetNameSafe(InventoryRef.Get()), *GetNameSafe(ReadyGrid.Get()),
            *GetNameSafe(ReadyPatos.Get()), *GetNameSafe(ReadyGenerator.Get()));
        return;
    }

    IsStartQueued = true;
    GetWorld()->GetTimerManager().SetTimerForNextTick(this, &ULevelManager::FinishGameplayStart);
}

void ULevelManager::FinishGameplayStart()
{
    if (!IsStartQueued || IsGameplayReady)
        return;

    if (!AreGameplayActorsReady())
    {
        IsStartQueued = false;
        return;
    }

    UCompatoSaveGame* Save = CurrentSave.Get();
    ReadyGenerator->InitializeGenerator(Save);
    ReadyPatos->SetGridManager(ReadyGrid.Get());

    if (IsValid(Save))
        ReadyPatos->RestoreSavedPatos(Save);

    if (IsValid(Save) && Save->SaveVersion >= 2)
    {
        InventoryRef->Items.Empty();
        for (const FSavedItemStack& Stack : Save->SavedItems)
        {
            UItemDefinition* Definition = Stack.ItemDefinition.LoadSynchronous();
            if (!IsValid(Definition) || Stack.Quantity <= 0)
                continue;

            FInventoryItem Item;
            Item.ItemDefinition = Definition;
            Item.IsFood = Definition->IsFood();
            Item.Quantity = Stack.Quantity;
            InventoryRef->Items.Add(Item);
        }
    }

    CanSaveWorld = !IsValid(Save) || (ReadyGrid->GetListOfBlocks().Num() == Save->SavedBlocks.Num() && ReadyPatos->GetPatoList().Num() == Save->SavedPatos.Num());
    if (!CanSaveWorld)
        UE_LOG(LogTemp, Error, TEXT("Room or resident count does not match the slot. Saving disabled for this load."));

    if (IsValid(Save))
        ReadyPatos->SpawnPato();

    if (CashWidgetClass)
        CashWidget = CreateWidget<UCashWidget>(GetWorld(), CashWidgetClass);

    if (IsValid(CashWidget))
    {
        CashWidget->AddToViewport();
        CashWidget->UpdateText(FText::AsNumber(CurrentCash));
    }
    else
        UE_LOG(LogTemp, Error, TEXT("StartGameplay: no cash widget. Check CashWidgetClassRef."));

    CurrentSave = nullptr;
    IsStartQueued = false;
    IsGameplayReady = true;
    OnGameplayReady.Broadcast();
}

void ULevelManager::ResetGameplayStart()
{
    if (IsValid(CashWidget))
        CashWidget->RemoveFromParent();

    CashWidget = nullptr;
    InventoryRef = nullptr;
    ReadyGrid.Reset();
    ReadyPatos.Reset();
    ReadyGenerator.Reset();
    IsGameplayReady = false;
    IsStartQueued = false;
    CanSaveWorld = false;
}
//====================================================================

void ULevelManager::AddCash(int32 CashAmt)
{
    CurrentCash += CashAmt;
    TotalEarnedCash += CashAmt;

    if (IsValid(CashWidget))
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

    if (IsValid(CashWidget))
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

bool ULevelManager::SaveGame(int32 SlotIndex)
{
    if (!IsValidSlot(SlotIndex) || !IsGameplayReady || !CanSaveWorld || !AreGameplayActorsReady())
        return false;

    const UWorld* World = GetWorld();
    const auto InThisWorld = [World](const UObject* Object)
        {
            return World && IsValid(Object) && Object->GetWorld() == World;
        };

    UE_LOG(LogTemp, Warning,
        TEXT("SaveCheck slot=%d Ready=%d CanSave=%d Inventory=%d Grid=%d Patos=%d Generator=%d"),
        SlotIndex, IsGameplayReady, CanSaveWorld,
        InThisWorld(InventoryRef.Get()), InThisWorld(ReadyGrid.Get()),
        InThisWorld(ReadyPatos.Get()), InThisWorld(ReadyGenerator.Get()));

    UCompatoSaveGame* Save = Cast<UCompatoSaveGame>(UGameplayStatics::CreateSaveGameObject(UCompatoSaveGame::StaticClass()));

    if (!IsValid(Save))
        return false;

    Save->CurrentLevel = CurrentLevel;
    Save->CurrentLevelThreshold = CurrentLevelThreshold;
    Save->CurrentCash = CurrentCash;
    Save->TotalEarnedCash = TotalEarnedCash;

    ReadyGrid->GridSaveData(Save);
    ReadyPatos->PatoSaveData(Save);

    Save->SaveVersion = 2;
    ReadyGenerator->GeneratorSaveData(Save);
    Save->PurchasedFurniture = PurchasedFurniture;

    for (const FInventoryItem& Item : InventoryRef->Items)
    {
        if (!IsValid(Item.ItemDefinition) || Item.Quantity <= 0)
            continue;

        FSavedItemStack Stack;
        Stack.ItemDefinition = Item.ItemDefinition.Get();
        Stack.Quantity = Item.Quantity;
        Save->SavedItems.Add(Stack);
    }

    Save->LastSavedAt = FDateTime::UtcNow();

    return UGameplayStatics::SaveGameToSlot(Save, GetSlotName(SlotIndex), 0);
}

bool ULevelManager::LoadGame(int32 SlotIndex)
{
    if (!DoesSlotExist(SlotIndex))
        return false;

    UCompatoSaveGame* LoadedSave = Cast<UCompatoSaveGame>(UGameplayStatics::LoadGameFromSlot(GetSlotName(SlotIndex), 0));

    if (!IsValid(LoadedSave) || LoadedSave->SaveVersion < 1 || LoadedSave->SaveVersion > 2 || LoadedSave->SavedBlocks.IsEmpty())
        return false;

    APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

    //Restore player input
    FInputModeGameAndUI InputMode;
    InputMode.SetHideCursorDuringCapture(false);

    PC->SetInputMode(InputMode);
    PC->bShowMouseCursor = true;

    ResetGameplayStart();
    CurrentSave = LoadedSave;
    PurchasedFurniture = LoadedSave->PurchasedFurniture;

    CurrentLevel = CurrentSave->CurrentLevel;
    CurrentLevelThreshold = CurrentSave->CurrentLevelThreshold;
    CurrentCash = CurrentSave->CurrentCash;
    TotalEarnedCash = CurrentSave->TotalEarnedCash;

    IsGameplayStarted = true;

    return true;
}

void ULevelManager::ReturnToMainMenu()
{
    IsGameplayStarted = false;
    CurrentSave = nullptr;

    UGameplayStatics::SetGamePaused(GetWorld(), false);

    UGameplayStatics::OpenLevel(GetWorld(),FName(*UGameplayStatics::GetCurrentLevelName(this)));
}

void ULevelManager::StartNewGame()
{
    APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

    // Restore player input
    FInputModeGameAndUI InputMode;
    InputMode.SetHideCursorDuringCapture(false);

    PC->SetInputMode(InputMode);
    PC->bShowMouseCursor = true;

    ResetGameplayStart();
    CurrentSave = nullptr;
    PurchasedFurniture.Empty();

    CurrentLevel = 1;
    CurrentLevelThreshold = 1000;
    CurrentCash = 250;
    TotalEarnedCash = 0;

    IsGameplayStarted = true;
}

bool ULevelManager::DoesSlotExist(int32 SlotIndex) const
{
    if (!IsValidSlot(SlotIndex))
        return false;

    return UGameplayStatics::DoesSaveGameExist(GetSlotName(SlotIndex), 0);
}

bool ULevelManager::DeleteSave(int32 SlotIndex)
{
    if (!DoesSlotExist(SlotIndex))
        return false;

    return UGameplayStatics::DeleteGameInSlot(GetSlotName(SlotIndex), 0);
}

bool ULevelManager::IsValidSlot(int32 SlotIndex) const
{
    return SlotIndex >= 1 && SlotIndex <= 5;
}

FString ULevelManager::GetSlotName(int32 SlotIndex) const
{
    return FString::Printf(TEXT("CompatoSlot_%d"), SlotIndex);
}