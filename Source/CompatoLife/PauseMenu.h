// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SaveMenu.h"
#include "PauseMenu.generated.h"

//Forward Declaration
class UButton;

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

	UPROPERTY(EditDefaultsOnly, Category = "PauseMenu|References")
	TSubclassOf<USaveMenu> SaveMenuClass;

	UPROPERTY()
	APlayerController* PC;

	//====================================================================
	//========================Protected Functions=========================
	//====================================================================

	UFUNCTION()
	void OnResumeClicked();

	UFUNCTION()
	void OnSaveClicked();

	UFUNCTION()
	void OnLoadClicked();

	void OpenSaveMenu(ESaveMenuMode Mode);
};