// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryPanel.h"
#include "ShopItemWidget.h"
#include "ItemDefinition.h"
#include "Components/Button.h"
#include "Components/Border.h"
#include "Components/WrapBox.h"

void UInventoryPanel::NativeConstruct()
{
    Super::NativeConstruct();

    InventoryPanelButton->OnClicked.AddDynamic(this, &UInventoryPanel::OnInventoryButtonClicked);
    FurnitureTabButton->OnClicked.AddDynamic(this, &UInventoryPanel::OnFurnitureTabButtonClicked);
    FoodTabButton->OnClicked.AddDynamic(this, &UInventoryPanel::OnFoodTabButtonClicked);

    ToggleShopVisibility();
}

void UInventoryPanel::OnInventoryButtonClicked()
{
    ToggleShopVisibility();
}

void UInventoryPanel::OnFurnitureTabButtonClicked()
{

}

void UInventoryPanel::OnFoodTabButtonClicked()
{
   
}

void UInventoryPanel::ToggleShopVisibility()
{
    if (IsInventoryOpen)
    {
        FurnitureTabButton->SetVisibility(ESlateVisibility::Hidden);
        FoodTabButton->SetVisibility(ESlateVisibility::Hidden);
        InventoryPanelBorder->SetVisibility(ESlateVisibility::Hidden);
        IsInventoryOpen = false;
    }
    else
    {
        FurnitureTabButton->SetVisibility(ESlateVisibility::Visible);
        FoodTabButton->SetVisibility(ESlateVisibility::Visible);
        InventoryPanelBorder->SetVisibility(ESlateVisibility::Visible);
        IsInventoryOpen = true;
    }
}
