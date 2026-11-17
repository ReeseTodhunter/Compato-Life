// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ShopItemWidget.generated.h"

//Forward Declarations
class UButton;
class UTextBlock;

UCLASS()
class COMPATOLIFE_API UShopItemWidget : public UUserWidget
{
	GENERATED_BODY()
	
	public:

		//====================================================================
		//=======================Public Functions=============================
		//====================================================================



	protected:

		virtual void NativeConstruct() override;

		//====================================================================
		//=======================Variable Declaration=========================
		//====================================================================

		UPROPERTY(meta = (BindWidget))
		UButton* ItemButton;

		UPROPERTY(meta = (BindWidget))
		UTextBlock* ItemName;

		UPROPERTY(meta = (BindWidget))
		UTextBlock* ItemCost;
};
