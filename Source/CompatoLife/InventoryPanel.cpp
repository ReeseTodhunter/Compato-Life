// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryPanel.h"
#include "ShopItemWidget.h"
#include "ItemDefinition.h"
#include "LevelManager.h"
#include "Inventory.h"
#include "InventoryItem.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"
#include "Components/Button.h"
#include "Components/Border.h"
#include "Components/WrapBox.h"

void UInventoryPanel::NativeConstruct()
{
    Super::NativeConstruct();

    //InventoryPanelButton->OnClicked.AddDynamic(this, &UInventoryPanel::OnInventoryButtonClicked);
    //FurnitureTabButton->OnClicked.AddDynamic(this, &UInventoryPanel::OnFurnitureTabButtonClicked);
    //FoodTabButton->OnClicked.AddDynamic(this, &UInventoryPanel::OnFoodTabButtonClicked);

	ToggleInventory(false);

    PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

    LM = GetGameInstance()->GetSubsystem<ULevelManager>();

    //if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(this->InputComponent))
    //{
    //    EIC->BindAction(IA_Esc, ETriggerEvent::Started, this, &UInventoryPanel::OnEscapeClicked);
    //}
}

void UInventoryPanel::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    if (!IsInventoryOpen || !LM || !LM->InventoryRef)
        return;

    int32 CurrentItemCount = 0;

    for (FInventoryItem& Item : LM->InventoryRef->Items)
    {
        if (!Item.ItemDefinition)
            continue;

        if (Item.ItemDefinition->IsFood() != IsFurnitureTabOpen)
            CurrentItemCount += Item.Quantity;
    }

    if (CurrentItemCount != LastItemCount)
        RefreshInventory();
}

void UInventoryPanel::OnEscapeClicked()
{
    ToggleInventory(!IsInventoryOpen);
}

void UInventoryPanel::OnInventoryButtonClicked()
{
    ToggleInventory(!IsInventoryOpen);
}

void UInventoryPanel::OnFurnitureTabButtonClicked()
{
    ToggleInventory(true);
    IsFurnitureTabOpen = true;
    RefreshInventory();
}

void UInventoryPanel::OnFoodTabButtonClicked()
{
    ToggleInventory(true);
    IsFurnitureTabOpen = false;
    RefreshInventory();
}

void UInventoryPanel::RefreshInventory()
{
    InventoryWrapBox->ClearChildren();
    LastItemCount = 0;

    for (FInventoryItem& Item : LM->InventoryRef->Items)
    {
        UItemDefinition* ItemDef = Item.ItemDefinition;

        if (!ItemDef)
            continue;

        if (ItemDef->IsFood() == IsFurnitureTabOpen)
            continue;

        UUserWidget* ItemWidget = CreateWidget<UUserWidget>(this, InventoryItemWidgetClass);

        FObjectPropertyBase* ItemDefProperty = CastField<FObjectPropertyBase>(ItemWidget->GetClass()->FindPropertyByName(TEXT("ItemDefinition")));
        
        if (ItemDefProperty)
            ItemDefProperty->SetObjectPropertyValue_InContainer(ItemWidget, ItemDef);

        FObjectPropertyBase* IconProperty = CastField<FObjectPropertyBase>(ItemWidget->GetClass()->FindPropertyByName(TEXT("ItemIcon")));
        
        if (IconProperty)
            IconProperty->SetObjectPropertyValue_InContainer(ItemWidget, ItemDef->ItemTexture);

        FObjectPropertyBase* InventoryPanelRef = CastField<FObjectPropertyBase>(ItemWidget->GetClass()->FindPropertyByName(TEXT("InventoryPanelRef")));

		InventoryPanelRef->SetObjectPropertyValue_InContainer(ItemWidget, this);

        if (FIntProperty* StackCountProperty = FindFProperty<FIntProperty>(ItemWidget->GetClass(), TEXT("StackCount")))
        {
            StackCountProperty->SetPropertyValue_InContainer(ItemWidget, Item.Quantity);
        }

        InventoryWrapBox->AddChildToWrapBox(ItemWidget);

        LastItemCount += Item.Quantity;
    }
}

void UInventoryPanel::ToggleInventory(bool Open)
{
        //FurnitureTabButton->SetVisibility(ESlateVisibility::Hidden);
        //FoodTabButton->SetVisibility(ESlateVisibility::Hidden);
        InventoryPanelBorder->SetVisibility(Open ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
        IsInventoryOpen = Open;
}
