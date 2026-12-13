// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SaveMenu.h"
#include "PauseMenu.generated.h"

//Forward Declaration
class UButton;
class UInputAction;
class UOptionsMenu;

UCLASS()
class COMPATOLIFE_API UPauseMenu : public UUserWidget
{
	GENERATED_BODY()

protected:

	virtual void NativeConstruct() override;

	//====================================================================
	//=======================Variables Declaration========================
	//====================================================================

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ResumeButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SaveButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> LoadButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> OptionsButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> MainMenuButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> QuitButton;

	UPROPERTY(EditDefaultsOnly, Category = "PauseMenu|References")
	TSubclassOf<USaveMenu> SaveMenuClass;

	UPROPERTY(EditDefaultsOnly, Category = "PauseMenu|References")
	TSubclassOf<UOptionsMenu> OptionsMenuClass;

	UPROPERTY()
	APlayerController* PC;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputAction> IA_Esc;

	//====================================================================
	//========================Protected Functions=========================
	//====================================================================

	UFUNCTION()
	void OnResumeClicked();

	UFUNCTION()
	void OnSaveClicked();

	UFUNCTION()
	void OnLoadClicked();

	UFUNCTION()
	void OnQuitClicked();

	UFUNCTION()
	void OnMainMenuClicked();

	UFUNCTION()
	void OpenSaveMenu(ESaveMenuMode Mode);

	UFUNCTION()
	void OnOptionsClicked();
};