// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemDefinition.h"
#include "Blueprint/UserWidget.h"
#include "ShopWidget.generated.h"

//Forward Declaration
class UButton;
class UWrapBox;
class UBorder;
class UShopItemWidget;
class UInputAction;
class UInventoryPanel;

UENUM(BlueprintType)
enum class EShopType : uint8
{
	Furniture,
	Food
};

UCLASS()
class COMPATOLIFE_API UShopWidget : public UUserWidget
{
	GENERATED_BODY()
	
	public:

		//====================================================================
		//=======================Public Functions=============================
		//====================================================================
		
		UFUNCTION()
		void OnShopButtonClicked();

		UFUNCTION()
		void OnFurnitureTabButtonClicked();

		UFUNCTION()
		void OnFoodTabButtonClicked();

		UFUNCTION()
		void RemoveFurnitureItem(UItemDefinition* ItemToRemove);

		UFUNCTION()
		void ClosShop();

		UFUNCTION()
		void CloseInv();

		UFUNCTION()
		void SetIsShopOpen(bool IsOpen) { IsShopOpen = IsOpen; };

	protected:

		virtual void NativeConstruct() override;

		//====================================================================
		//=======================Variable Declaration=========================
		//====================================================================

		UPROPERTY(meta = (BindWidget))
		UButton* ShopButton;

		UPROPERTY(meta = (BindWidget))
		UButton* FurnitureTabButton;

		UPROPERTY(meta = (BindWidget))
		UButton* FoodTabButton;

		UPROPERTY(meta = (BindWidget))
		UBorder* ShopBorder;

		UPROPERTY(meta = (BindWidget))
		UWrapBox* ShopWrapBox;

		UPROPERTY(EditDefaultsOnly, Category = "Items|Furniture Items")
		TArray<UItemDefinition*> FurnitureItems;
			
		UPROPERTY(EditDefaultsOnly, Category = "Items|Food Items")
		TArray<UItemDefinition*> FoodItems;

		UPROPERTY(EditDefaultsOnly, Category = "Shop|Widget")
		TSubclassOf<UShopItemWidget> ButtonWidgetClass;

		UPROPERTY()
		EShopType ActiveShop = EShopType::Furniture;

		UPROPERTY()
		bool IsShopOpen = false;

		UPROPERTY()
		APlayerController* PC;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
		TObjectPtr<UInputAction> IA_Esc;

		UPROPERTY()
		TObjectPtr<UInventoryPanel> InventoryPanelRef;
};
