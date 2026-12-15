// Fill out your copyright notice in the Description page of Project Settings.


#include "ConfirmationWidget.h"

#include "LevelManager.h"
#include "Block.h"
#include "GridManager.h"
#include "SaveMenu.h"

#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void UConfirmationWidget::NativeConstruct()
{
    Super::NativeConstruct();

    NoButton->OnClicked.AddDynamic(this, &UConfirmationWidget::OnNoButtonClicked);
    YesButton->OnClicked.AddDynamic(this, &UConfirmationWidget::OnYesButtonClicked);
}

void UConfirmationWidget::SpawnConfirmationWidget(int32 Cost, ABlock* BlockRef, AGridManager* GM)
{
    BlockCost = Cost;
    Block = BlockRef;
    GridManagerRef = GM;

    FText Msg = FText::Format(FText::FromString(TEXT("Buy Block for {0}?")),FText::AsNumber(BlockCost));

    ConfirmationMsg->SetText(Msg);
}

void UConfirmationWidget::OnNoButtonClicked()
{
    if (IsSaveMenu)
    {
        IsSaveMenu = false;
        SaveMenu->CancelOverwrite();
        return;
    }

    GridManagerRef->RemoveConfirmationWidget();
}

void UConfirmationWidget::OnYesButtonClicked()
{
    if (IsSaveMenu)
    {
        SaveMenu->ConfirmOverwrite();
        return;
    }

    ULevelManager* LM = GetGameInstance()->GetSubsystem<ULevelManager>();

    if ((LM->GetCurrentCash() - BlockCost) >= 0.0f)
    {
        LM->RemoveCash(BlockCost);
        BlockCost += IncrementCost;
        Block->SetIsOwned(true, BlockCost);
        Block->UpdateBlockStatusMesh(EBlockStatus::Empty);

        //Play SFX
        if (IsValid(MoneySoundEffect))
        {
            const float Pitch = FMath::FRandRange(0.9f, 1.1f);
            const float Volume = 1.0f;
            UGameplayStatics::PlaySound2D(this, MoneySoundEffect, Volume, Pitch);
            UE_LOG(LogTemp, Log, TEXT("Played Block Bought Sound"));
        }

        GridManagerRef->RemoveConfirmationWidget();
    }
    else
    {
        if (IsValid(DeniedSoundEffect))
        {
            const float Pitch = FMath::FRandRange(0.9f, 1.1f);
            const float Volume = 1.0f;
            UGameplayStatics::PlaySound2D(this, DeniedSoundEffect, Volume, Pitch);
            UE_LOG(LogTemp, Log, TEXT("Played Block Bought Sound"));
        }
    }
}

void UConfirmationWidget::SaveMenuInitialization(USaveMenu* Parent)
{
    ConfirmationMsg->SetText(FText::FromString(TEXT("This will overwrite your previous save")));
    SaveMenu = Parent;
    IsSaveMenu = true;
}