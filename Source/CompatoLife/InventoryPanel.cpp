// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryPanel.h"

#include "ShopItemWidget.h"
#include "ItemDefinition.h"
#include "LevelManager.h"
#include "Inventory.h"
#include "InventoryItem.h"
#include "PlayerPawn.h"

#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"
#include "Components/WrapBox.h"

void UInventoryPanel::NativeConstruct()
{
    Super::NativeConstruct();

    //InventoryPanelButton->OnClicked.AddDynamic(this, &UInventoryPanel::OnInventoryButtonClicked);
    //FurnitureTabButton->OnClicked.AddDynamic(this, &UInventoryPanel::OnFurnitureTabButtonClicked);
    BackButton->OnClicked.AddDynamic(this, &UInventoryPanel::OnBackButtonClicked);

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

void UInventoryPanel::OnBackButtonClicked()
{
    APlayerPawn* PP = Cast<APlayerPawn>(GetOwningPlayerPawn());

    BackButton->SetVisibility(ESlateVisibility::Collapsed);

    ToggleInventory(!IsInventoryOpen);

    if (!IsValid(PP) || !PP->GetIsBlockSelected())
        return;

    PP->SetPlayerState(EPlayerState::UNLOCKED);
    PP->ToggleSelectedBlock(FVector::ZeroVector, false);
    PP->SetBaseRentWidgetVisibility(false);
}

void UInventoryPanel::OnInventoryButtonClicked()
{
    ToggleInventory(!IsInventoryOpen);
}

void UInventoryPanel::OnFurnitureTabButtonClicked()
{
    BackButton->SetVisibility(ESlateVisibility::Visible);

    ToggleInventory(true);
    IsFurnitureTabOpen = true;

    WrapBox1->SetVisibility(ESlateVisibility::Visible);
    WrapBox1->SetBrushColor(FLinearColor(FColor::FromHex(TEXT("9EB9F3")))); // Light Blue
    WrapBox1Text->SetText(FText::FromString(TEXT("Beds")));

    WrapBox2->SetVisibility(ESlateVisibility::Visible);
    WrapBox2->SetBrushColor(FLinearColor(FColor::FromHex(TEXT("66C5CC")))); // Blue
    WrapBox2Text->SetText(FText::FromString(TEXT("Chair")));

    WrapBox3->SetVisibility(ESlateVisibility::Visible);
    WrapBox3->SetBrushColor(FLinearColor(FColor::FromHex(TEXT("F6CF71")))); // Yellow
    WrapBox3Text->SetText(FText::FromString(TEXT("Drawers")));

    WrapBox4->SetVisibility(ESlateVisibility::Visible);
    WrapBox4->SetBrushColor(FLinearColor(FColor::FromHex(TEXT("DCB0F2")))); // Purple
    WrapBox4Text->SetText(FText::FromString(TEXT("TV")));

    WrapBox5->SetVisibility(ESlateVisibility::Visible);
    WrapBox5->SetBrushColor(FLinearColor(FColor::FromHex(TEXT("FE88B1")))); // Pink
    WrapBox5Text->SetText(FText::FromString(TEXT("Mirror")));

    WrapBox6->SetVisibility(ESlateVisibility::Visible);
    WrapBox6->SetBrushColor(FLinearColor(FColor::FromHex(TEXT("87C55F")))); // Green
    WrapBox6Text->SetText(FText::FromString(TEXT("Wallpaper")));

    RefreshInventory();
}

void UInventoryPanel::OnFoodTabButtonClicked()
{
    ToggleInventory(true);
    IsFurnitureTabOpen = false;

    BackButton->SetVisibility(ESlateVisibility::Collapsed);

    WrapBox1->SetVisibility(ESlateVisibility::Visible);
    WrapBox1->SetBrushColor(FLinearColor(FColor::FromHex(TEXT("F89C74")))); // Orange
    WrapBox1Text->SetText(FText::FromString(TEXT("Food")));

    WrapBox2->SetVisibility(ESlateVisibility::Collapsed);
    WrapBox3->SetVisibility(ESlateVisibility::Collapsed);
    WrapBox4->SetVisibility(ESlateVisibility::Collapsed);
    WrapBox5->SetVisibility(ESlateVisibility::Collapsed);
    WrapBox6->SetVisibility(ESlateVisibility::Collapsed);

    RefreshInventory();
}

void UInventoryPanel::RefreshInventory()
{
    ClearAllWrapBoxes();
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

        if (!IsFurnitureTabOpen)
        {
            InventoryWrapBox1->AddChildToWrapBox(ItemWidget);
        }
        else
        {
            UFurnitureData* ItemFurnitureData = ItemDef->FurnitureData;

            if (!IsValid(ItemFurnitureData))
                return;

            switch (ItemFurnitureData->FurnitureType)
            {
                case EFurnitureType::Bed:
                {
                    InventoryWrapBox1->AddChildToWrapBox(ItemWidget);
                    break;
                }

                case EFurnitureType::Chair:
                {
                    InventoryWrapBox2->AddChildToWrapBox(ItemWidget);
                    break;
                }

                case EFurnitureType::TVSet:
                {
                    InventoryWrapBox3->AddChildToWrapBox(ItemWidget);
                    break;
                }

                case EFurnitureType::TV:
                {
                    InventoryWrapBox4->AddChildToWrapBox(ItemWidget);
                    break;
                }

                case EFurnitureType::Mirror:
                {
                    InventoryWrapBox5->AddChildToWrapBox(ItemWidget);
                    break;
                }

                case EFurnitureType::Wallpaper:
                {
                    InventoryWrapBox6->AddChildToWrapBox(ItemWidget);
                    break;
                }
            }
        }

        LastItemCount += Item.Quantity;
    }
}

void UInventoryPanel::ToggleInventory(bool Open)
{
    //FurnitureTabButton->SetVisibility(ESlateVisibility::Hidden);
    //FoodTabButton->SetVisibility(ESlateVisibility::Hidden);
    InventoryPanelBorder->SetVisibility(Open ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
    IsInventoryOpen = Open;

    if (!Open)
        BackButton->SetVisibility(ESlateVisibility::Hidden);
}

void UInventoryPanel::ClearAllWrapBoxes()
{
    InventoryWrapBox1->ClearChildren();
    InventoryWrapBox2->ClearChildren();
    InventoryWrapBox3->ClearChildren();
    InventoryWrapBox4->ClearChildren();
    InventoryWrapBox5->ClearChildren();
    InventoryWrapBox6->ClearChildren();
}