// Fill out your copyright notice in the Description page of Project Settings.


#include "ShopWidget.h"
#include "ShopItemWidget.h"

#include "LevelManager.h"
#include "ItemDefinition.h"
#include "PlayerPawn.h"

#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Components/Button.h"
#include "Components/Border.h"
#include "Components/WrapBox.h"
#include "Engine/GameInstance.h"

void UShopWidget::NativeConstruct()
{
    Super::NativeConstruct();
    PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

    ShopButton->OnClicked.AddDynamic(this, &UShopWidget::OnShopButtonClicked);
    FurnitureTabButton->OnClicked.AddDynamic(this, &UShopWidget::OnFurnitureTabButtonClicked);
    FoodTabButton->OnClicked.AddDynamic(this, &UShopWidget::OnFoodTabButtonClicked);
    
    OnFurnitureTabButtonClicked();
    ClosShop();
}

void UShopWidget::OnShopButtonClicked()
{
    ClosShop();
}

void UShopWidget::OnFurnitureTabButtonClicked()
{
    ActiveShop = EShopType::Furniture;

    ShopWrapBox->ClearChildren();

    ULevelManager* LM = GetGameInstance()->GetSubsystem<ULevelManager>();

    for (UItemDefinition* Item : FurnitureItems)
    {
        if (!IsValid(Item) || (IsValid(LM) && LM->PurchasedFurniture.Contains(TSoftObjectPtr<UItemDefinition>(Item))))
            continue;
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
    if (!IsValid(ItemToRemove))
        return;

    ULevelManager* LM = GetGameInstance()->GetSubsystem<ULevelManager>();
    if (IsValid(LM))
        LM->PurchasedFurniture.AddUnique(TSoftObjectPtr<UItemDefinition>(ItemToRemove));

    FurnitureItems.Remove(ItemToRemove);
}

void UShopWidget::ClosShop()
{
    if (APlayerPawn* PlayerPawn = Cast<APlayerPawn>(PC->GetPawn()))
    {
        if(IsShopOpen)
            PlayerPawn->ToggleSelectedBlock(PlayerPawn->GetActorLocation(), false);

		PlayerPawn->SetPlayerState(EPlayerState::UNLOCKED);
    }

    SetVisibility(ESlateVisibility::Hidden);
    IsShopOpen = false;
}
