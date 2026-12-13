// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainMenuWidget.generated.h"

// Forward Declarations
class USaveMenu;
class UButton;
class UBorder;
class UOptionsMenu;
class ULevelManager;

UCLASS()
class COMPATOLIFE_API UMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()
	
	public:

		//====================================================================
		//=======================Public Functions=============================
		//====================================================================

		UFUNCTION()
		void OnNewGameButtonClicked();

		UFUNCTION()
		void OnLoadGameButtonClicked();

		UFUNCTION()
		void OnOptionsButtonClicked();

		UFUNCTION()
		void OnQuitButtonClicked();

		UFUNCTION(BlueprintImplementableEvent, Category = "Menu")
		void OpenLoadMenu();

	protected:

		virtual void NativeConstruct() override;

		//====================================================================
		//=======================Variable Declaration=========================
		//====================================================================

		UPROPERTY(meta = (BindWidget))
		UButton* NewGame;

		UPROPERTY(meta = (BindWidget))
		UButton* LoadGame;

		UPROPERTY(meta = (BindWidget))
		UButton* Options;

		UPROPERTY(meta = (BindWidget))
		UButton* Quit;

		UPROPERTY(meta = (BindWidget))
		UBorder* MainMenuBorder;

		UPROPERTY(EditDefaultsOnly, Category = "Menu")
		TSubclassOf<UOptionsMenu> OptionsMenuClass;

		UPROPERTY()
		APlayerController* PC;

		UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Menu")
		FName GameplayLevelName;

		UPROPERTY(EditDefaultsOnly, Category = "Menu")
		TSubclassOf<USaveMenu> SaveMenuClass;

		UPROPERTY()
		ULevelManager* LM;
};
