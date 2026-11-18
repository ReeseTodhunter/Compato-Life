// Fill out your copyright notice in the Description page of Project Settings.


#include "ShopWidget.h"
#include "ShopItemWidget.h"
#include "ItemDefinition.h"
#include "Components/Button.h"
#include "Components/Border.h"
#include "Components/WrapBox.h"

void UShopWidget::NativeConstruct()
{
    Super::NativeConstruct();

    ShopButton->OnClicked.AddDynamic(this, &UShopWidget::OnShopButtonClicked);
    FurnitureTabButton->OnClicked.AddDynamic(this, &UShopWidget::OnFurnitureTabButtonClicked);
    FoodTabButton->OnClicked.AddDynamic(this, &UShopWidget::OnFoodTabButtonClicked);

    ToggleShopVisibility();
}

void UShopWidget::OnShopButtonClicked()
{
    ToggleShopVisibility();
}

void UShopWidget::OnFurnitureTabButtonClicked()
{
    ActiveShop = EShopType::Furniture;

    ShopWrapBox->ClearChildren();

    for (UItemDefinition* Item : FurnitureItems)
    {
        UShopItemWidget* ItemWidget = CreateWidget<UShopItemWidget>(this, ButtonWidgetClass);

        ItemWidget->InitializeShopItemWidget(Item, this);

        ShopWrapBox->AddChildToWrapBox(ItemWidget);
    }
}

void UShopWidget::OnFoodTabButtonClicked()
{
    ActiveShop = EShopType::Food;

    ShopWrapBox->ClearChildren();

    for (UItemDefinition* Item : FoodItems)
    {
        UShopItemWidget* ItemWidget = CreateWidget<UShopItemWidget>(this, ButtonWidgetClass);

        ItemWidget->InitializeShopItemWidget(Item, this);

        ShopWrapBox->AddChildToWrapBox(ItemWidget);
    }
}

void UShopWidget::RemoveFurnitureItem(UItemDefinition* ItemToRemove)
{
    FurnitureItems.Remove(ItemToRemove);
}

void UShopWidget::ToggleShopVisibility()
{
    if (IsShopOpen)
    {
        FurnitureTabButton->SetVisibility(ESlateVisibility::Hidden);
        FoodTabButton->SetVisibility(ESlateVisibility::Hidden);
        ShopBorder->SetVisibility(ESlateVisibility::Hidden);
        IsShopOpen = false;
    }
    else
    {
        FurnitureTabButton->SetVisibility(ESlateVisibility::Visible);
        FoodTabButton->SetVisibility(ESlateVisibility::Visible);
        ShopBorder->SetVisibility(ESlateVisibility::Visible);
        IsShopOpen = true;
    }
}
