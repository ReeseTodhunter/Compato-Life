// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PatoInfoWidget.generated.h"

//Forward Declaration
class UButton;
class UWrapBox;
class UBorder;
class UTextBlock;
class UImage;
class APato;
class UInputAction;

UCLASS()
class COMPATOLIFE_API UPatoInfoWidget : public UUserWidget
{
	GENERATED_BODY()
	
	public:

		//====================================================================
		//=======================Public Functions=============================
		//====================================================================

		UFUNCTION()
		void InitializeWidget(APato* Pato);

		UFUNCTION()
		void SetWidgetVisibility(bool Visible);

		UFUNCTION()
		void UpdateAllBars();

		UFUNCTION()
		void OnCloseButtonClicked();

		UFUNCTION()
		void OnEvictButtonClicked();

		UFUNCTION()
		void UpdateCircularBar(UImage* Indicator, float CurrentValue);

	protected:

		virtual void NativeConstruct() override;

		//====================================================================
		//=======================Variable Declaration=========================
		//====================================================================
		
		UPROPERTY(meta = (BindWidget))
		UButton* CloseButton;

		UPROPERTY(meta = (BindWidget))
		UButton* EvictButton;

		UPROPERTY(meta = (BindWidget))
		UBorder* PatoInfoBorder;

		UPROPERTY(meta = (BindWidget))
		UImage* HungerBar;

		UPROPERTY(meta = (BindWidget))
		UImage* EnergyBar;

		UPROPERTY(meta = (BindWidget))
		UImage* SocialBar;

		UPROPERTY(meta = (BindWidget))
		UImage* FunBar;

		UPROPERTY(meta = (BindWidget))
		UImage* HappinessBar;

		UPROPERTY(meta = (BindWidget))
		UTextBlock* CharismaBar;

		UPROPERTY(meta = (BindWidget))
		UTextBlock* DexterityBar;

		UPROPERTY(meta = (BindWidget))
		UTextBlock* ResillienceBar;

		UPROPERTY(meta = (BindWidget))
		UTextBlock* CreativityBar;

		UPROPERTY(meta = (BindWidget))
		UTextBlock* InteligenceBar;

		UPROPERTY(meta = (BindWidget))
		UTextBlock* PatoName;

		UPROPERTY()
		APato* SelectedPato;

		UPROPERTY()
		APlayerController* PC;

		UPROPERTY()
		FVector OldPos;
};
