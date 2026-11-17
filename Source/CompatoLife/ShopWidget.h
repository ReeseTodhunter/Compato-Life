// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemDefinition.h"
#include "Blueprint/UserWidget.h"
#include "ShopWidget.generated.h"

//Forward Declaration
class UButton;
class UUniformGridPanel;
class UBorder;
class UShopItemWidget;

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
		void ToggleShopVisibility();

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
		UUniformGridPanel* ShopUniformGrid;

		UPROPERTY(EditDefaultsOnly, Category = "Items|Furniture Items")
		TArray<UItemDefinition*> FurnitureItems;

		UPROPERTY(EditDefaultsOnly, Category = "Items|Food Items")
		TArray<UItemDefinition*> FoodItems;

		UPROPERTY(EditDefaultsOnly, Category = "Shop|Widget")
		TSubclassOf<UShopItemWidget> ButtonWidgetClass;

		UPROPERTY()
		EShopType ActiveShop = EShopType::Furniture;

		UPROPERTY()
		bool IsShopOpen = true;
};
