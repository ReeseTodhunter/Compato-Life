// Fill out your copyright notice in the Description page of Project Settings.


#include "ShopWidget.h"
#include "ShopItemWidget.h"
#include "Components/Button.h"
#include "Components/Border.h"
#include "Components/UniformGridPanel.h"
#include "Components/UniformGridSlot.h"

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

    for (int32 i = 0; i < 5; i++)
    {
        UShopItemWidget* Item = CreateWidget<UShopItemWidget>(GetWorld(), ButtonWidgetClass);

        UUniformGridSlot* GridSlot = ShopUniformGrid->AddChildToUniformGrid(Item);

        GridSlot->SetRow(i / 4);
        GridSlot->SetColumn(i % 4);
    }
}

void UShopWidget::OnFoodTabButtonClicked()
{
    ActiveShop = EShopType::Food;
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
