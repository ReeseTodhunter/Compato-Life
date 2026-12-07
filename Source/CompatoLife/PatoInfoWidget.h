// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PatoInfoWidget.generated.h"

//Forward Declaration
class UButton;
class UWrapBox;
class UBorder;
class UProgressBar;
class APato;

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

	protected:

		virtual void NativeConstruct() override;

		//====================================================================
		//=======================Variable Declaration=========================
		//====================================================================

		UPROPERTY(meta = (BindWidget))
		UButton* CloseButton;

		UPROPERTY(meta = (BindWidget))
		UBorder* PatoInfoBorder;

		UPROPERTY(meta = (BindWidget))
		UProgressBar* SocialBar;

		UPROPERTY(meta = (BindWidget))
		UProgressBar* EnergyBar;

		UPROPERTY(meta = (BindWidget))
		UProgressBar* HungerBar;

		UPROPERTY(meta = (BindWidget))
		UProgressBar* FunBar;

		UPROPERTY(meta = (BindWidget))
		UProgressBar* HappinessBar;

		UPROPERTY(meta = (BindWidget))
		UProgressBar* CharismaBar;

		UPROPERTY(meta = (BindWidget))
		UProgressBar* DexterityBar;

		UPROPERTY(meta = (BindWidget))
		UProgressBar* ResillienceBar;

		UPROPERTY(meta = (BindWidget))
		UProgressBar* CreativityBar;

		UPROPERTY(meta = (BindWidget))
		UProgressBar* InteligenceBar;

		UPROPERTY()
		APato* SelectedPato;

		UPROPERTY()
		APlayerController* PC;

		UPROPERTY()
		FVector OldPos;

};
