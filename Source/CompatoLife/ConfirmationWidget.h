// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ConfirmationWidget.generated.h"

//Forward Declaration
class UButton;
class UTextBlock;
class ABlock;
class AGridManager;

UCLASS()
class COMPATOLIFE_API UConfirmationWidget : public UUserWidget
{
	GENERATED_BODY()
	
	public:

		//====================================================================
		//=======================Public Functions=============================
		//====================================================================

		UFUNCTION()
		void SpawnConfirmationWidget(int32 Cost, ABlock* BlockRef, AGridManager* GridManagerRef);

		UFUNCTION()
		void OnNoButtonClicked();

		UFUNCTION()
		void OnYesButtonClicked();

	protected:

		virtual void NativeConstruct() override;

		//====================================================================
		//=======================Variable Declaration=========================
		//====================================================================

		UPROPERTY(meta = (BindWidget))
		UButton* NoButton;

		UPROPERTY(meta = (BindWidget))
		UButton* YesButton;

		UPROPERTY(meta = (BindWidget))
		UTextBlock* ConfirmationMsg;

		UPROPERTY()
		int32 BlockCost;

		UPROPERTY()
		ABlock* Block;

		UPROPERTY()
		AGridManager* GridManagerRef;

		UPROPERTY()
		int32 IncrementCost = 250;
};
