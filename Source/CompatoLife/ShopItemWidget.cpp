// Fill out your copyright notice in the Description page of Project Settings.


#include "ShopItemWidget.h"
#include "ItemDefinition.h"
#include "LevelManager.h"
#include "Inventory.h"
#include "ShopWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

void UShopItemWidget::NativeConstruct()
{
    Super::NativeConstruct();

    ItemButton->OnClicked.AddDynamic(this, &UShopItemWidget::OnItemButtonClicked);

    PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

    LM = GetGameInstance()->GetSubsystem<ULevelManager>();
}

void UShopItemWidget::InitializeShopItemWidget(UItemDefinition* ShopItem, UShopWidget* ShopWidget)
{
    ShopWidgetRef = ShopWidget;
    Item = ShopItem;
    ItemIcon->SetBrushFromTexture(Item->ItemTexture);
    ItemName->SetText(FText::FromName(Item->ItemName));
    ItemCost->SetText(FText::AsNumber(Item->ItemCost));
}

void UShopItemWidget::OnItemButtonClicked()
{
    int32 CurrentCash = LM->GetCurrentCash();
    int32 ItemPrice = Item->ItemCost;

    const float Pitch = FMath::FRandRange(0.8f, 1.2f);
    const float Volume = 1.0f;

    if (CurrentCash - ItemPrice >= 0)
    {
        LM->InventoryRef->AddToInventory(Item, 1);
        LM->RemoveCash(ItemPrice);

        if (!SuccessClickSounds.IsEmpty())
        {
            const int32 RandomIndex = FMath::RandRange(0, SuccessClickSounds.Num() - 1);
            UGameplayStatics::PlaySound2D(this, SuccessClickSounds[RandomIndex], Volume, Pitch);
            UE_LOG(LogTemp, Log, TEXT("Played Item Bought"));
        }
    }
    else
    {
        if (!FailClickSounds.IsEmpty())
        {
            const int32 RandomIndex = FMath::RandRange(0, FailClickSounds.Num() - 1);
            UGameplayStatics::PlaySound2D(this, SuccessClickSounds[RandomIndex], Volume, Pitch);
            UE_LOG(LogTemp, Log, TEXT("Played Item Bought"));
        }
    }
}