// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ShopItemWidget.generated.h"

//Forward Declarations
class UButton;
class UTextBlock;
class UItemDefinition;
class UImage;
class ULevelManager;
class UShopWidget;

UCLASS()
class COMPATOLIFE_API UShopItemWidget : public UUserWidget
{
	GENERATED_BODY()
	
	public:

		//====================================================================
		//=======================Public Functions=============================
		//====================================================================

		UFUNCTION()
		void InitializeShopItemWidget(UItemDefinition* ShopItem, UShopWidget* ShopWidget);

		UFUNCTION()
		void OnItemButtonClicked();

	protected:

		virtual void NativeConstruct() override;

		//====================================================================
		//=======================Variable Declaration=========================
		//====================================================================

		UPROPERTY(meta = (BindWidget))
		UButton* ItemButton;

		UPROPERTY(meta = (BindWidget))
		UImage* ItemIcon;

		UPROPERTY(meta = (BindWidget))
		UTextBlock* ItemName;

		UPROPERTY(meta = (BindWidget))
		UTextBlock* ItemCost;

		UPROPERTY()
		UItemDefinition* Item;

		UPROPERTY()
		APlayerController* PC;

		UPROPERTY()
		ULevelManager* LM;

		UPROPERTY()
		UShopWidget* ShopWidgetRef;

		UPROPERTY(EditDefaultsOnly, Category = "Audio")
		TArray<TObjectPtr<USoundBase>> SuccessClickSounds;

		UPROPERTY(EditDefaultsOnly, Category = "Audio")
		TArray<TObjectPtr<USoundBase>> FailClickSounds;
};
