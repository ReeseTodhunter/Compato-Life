// Fill out your copyright notice in the Description page of Project Settings.


#include "SaveMenu.h"

#include "LevelManager.h"
#include "ConfirmationWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"

void USaveMenu::NativeConstruct()
{
    Super::NativeConstruct();

    Slot1->OnClicked.AddUniqueDynamic(this, &USaveMenu::OnSlot1Clicked);

    Slot2->OnClicked.AddUniqueDynamic(this, &USaveMenu::OnSlot2Clicked);

    Slot3->OnClicked.AddUniqueDynamic(this, &USaveMenu::OnSlot3Clicked);

    Slot4->OnClicked.AddUniqueDynamic(this, &USaveMenu::OnSlot4Clicked);

    Slot5->OnClicked.AddUniqueDynamic(this, &USaveMenu::OnSlot5Clicked);

    BackButton->OnClicked.AddUniqueDynamic(this, &USaveMenu::OnBackClicked);

    MenuTitle->SetText(FText::FromString(CurrentMode == ESaveMenuMode::Save ? TEXT("Save Game") : TEXT("Load Game")));

    StatusText->SetText(FText::GetEmpty());

    RefreshSlots();

    PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

    if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(this->InputComponent))
    {
        EIC->BindAction(IA_Esc, ETriggerEvent::Started, this, &USaveMenu::OnBackClicked);
    }
}

void USaveMenu::InitializeMenu(ESaveMenuMode Mode, FName LevelName, UUserWidget* PreviousMenu)
{
    CurrentMode = Mode;
    GameplayLevelName = LevelName;
    ParentMenu = PreviousMenu;
    PendingOverwriteSlot = 0;
}

void USaveMenu::RefreshSlots()
{
    ULevelManager* LM = GetGameInstance()->GetSubsystem<ULevelManager>();

    if (!IsValid(LM))
        return;

    UButton* Buttons[] =
    {
        Slot1.Get(),
        Slot2.Get(),
        Slot3.Get(),
        Slot4.Get(),
        Slot5.Get()
    };

    for (int32 i = 0; i < 5; ++i)
    {
        bool Occupied = LM->DoesSlotExist(i + 1);

        Buttons[i]->SetIsEnabled(CurrentMode == ESaveMenuMode::Save || Occupied);

        UTextBlock* Label = Cast<UTextBlock>(Buttons[i]->GetChildAt(0));

        if (IsValid(Label))
            Label->SetText(FText::Format(FText::FromString(TEXT("Slot {0} - {1}")), FText::AsNumber(i + 1), FText::FromString(Occupied ? TEXT("Occupied") : TEXT("Empty"))));
    }
}

void USaveMenu::SelectSlot(int32 SlotIndex)
{
    ULevelManager* LM = GetGameInstance()->GetSubsystem<ULevelManager>();

    if (!IsValid(LM))
        return;

    if (CurrentMode == ESaveMenuMode::Save)
    {
        if (LM->DoesSlotExist(SlotIndex))
        {
            PendingOverwriteSlot = SlotIndex;

            if (!IsValid(ConfirmationWidget) && ConfirmationWidgetClass)
            {
                ConfirmationWidget = CreateWidget<UConfirmationWidget>(PC, ConfirmationWidgetClass);

                if (IsValid(ConfirmationWidget))
                {
                    ConfirmationWidget->SaveMenuInitialization(this);
                    ConfirmationWidget->AddToViewport(101);

                    SetVisibility(ESlateVisibility::Collapsed);
                }
            }

            return;
        }

        const bool Success = LM->SaveGame(SlotIndex);
        StatusText->SetText(FText::FromString(Success ? TEXT("Game saved successfully!") : TEXT("Failed to save game.")));
        RefreshSlots();

        return;
    }

    // Load mode
    if (GameplayLevelName.IsNone())
        return;

    if (!LM->LoadGame(SlotIndex))
    {
        StatusText->SetText(FText::FromString(TEXT("Failed to load game.")));

        return;
    }

    if (IsValid(PC))
    {
        FInputModeGameAndUI InputMode;
        InputMode.SetHideCursorDuringCapture(false);

        PC->SetInputMode(InputMode);
        PC->bShowMouseCursor = true;
    }

    UGameplayStatics::SetGamePaused(this, false);

    if (IsValid(ParentMenu))
        ParentMenu->RemoveFromParent();

    RemoveFromParent();

    UGameplayStatics::OpenLevel(this, GameplayLevelName);
}

void USaveMenu::OnBackClicked()
{
    PendingOverwriteSlot = 0;

    if (IsValid(ParentMenu))
        ParentMenu->SetVisibility(ESlateVisibility::Visible);
    
    CancelOverwrite();

    RemoveFromParent();
}

void USaveMenu::OnSlot1Clicked()
{
    SelectSlot(1);
}

void USaveMenu::OnSlot2Clicked()
{
    SelectSlot(2);
}

void USaveMenu::OnSlot3Clicked()
{
    SelectSlot(3);
}

void USaveMenu::OnSlot4Clicked()
{
    SelectSlot(4);
}

void USaveMenu::OnSlot5Clicked()
{
    SelectSlot(5);
}

void USaveMenu::ConfirmOverwrite()
{
    int32 SlotIndex = PendingOverwriteSlot;

    CancelOverwrite();

    if (SlotIndex >= 1 && SlotIndex <= 5)
    {
        ULevelManager* LM = GetGameInstance()->GetSubsystem<ULevelManager>();

        if (!IsValid(LM))
            return;

        const bool Success = LM->SaveGame(SlotIndex);
        StatusText->SetText(FText::FromString(Success ? TEXT("Game saved successfully!") : TEXT("Failed to save game.")));
        RefreshSlots();

    }
}

void USaveMenu::CancelOverwrite()
{
    PendingOverwriteSlot = 0;

    if (IsValid(ConfirmationWidget))
    {
        ConfirmationWidget->RemoveFromParent();
        ConfirmationWidget = nullptr;
    }

    SetVisibility(ESlateVisibility::Visible);
}