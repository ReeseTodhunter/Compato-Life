// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenuWidget.h"

#include "LevelManager.h"
#include "SaveMenu.h"

#include "Kismet/GameplayStatics.h"
#include "Components/Button.h"

void UMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	LM = GetGameInstance()->GetSubsystem<ULevelManager>();

	if (!UGameplayStatics::DoesSaveGameExist("CompatoSlot_1", 0))
		LoadGame->SetVisibility(ESlateVisibility::Collapsed);

	NewGame->OnClicked.AddDynamic(this, &UMainMenuWidget::OnNewGameButtonClicked);
	
	if (UGameplayStatics::DoesSaveGameExist("CompatoSlot_1", 0))
		LoadGame->OnClicked.AddDynamic(this, &UMainMenuWidget::OnLoadGameButtonClicked);
	
	Options->OnClicked.AddDynamic(this, &UMainMenuWidget::OnOptionsButtonClicked);
	Quit->OnClicked.AddDynamic(this, &UMainMenuWidget::OnQuitButtonClicked);
}

void UMainMenuWidget::OnNewGameButtonClicked()
{
	if (!IsValid(LM))
		return;

	LM->StartNewGame();

	FName LevelName = FName(*UGameplayStatics::GetCurrentLevelName(GetWorld(), true));

	UGameplayStatics::SetGamePaused(GetWorld(), false);

	RemoveFromParent();

	//Reload current level
	UGameplayStatics::OpenLevel(GetWorld(), LevelName);
}

void UMainMenuWidget::OnLoadGameButtonClicked()
{
    if (!SaveMenuClass)
        return;

    USaveMenu* SaveMenu = CreateWidget<USaveMenu>(GetOwningPlayer(), SaveMenuClass);

    if (!IsValid(SaveMenu))
        return;

	FName LevelName(*UGameplayStatics::GetCurrentLevelName(this, true));
	SaveMenu->InitializeMenu(ESaveMenuMode::Load, LevelName, this);

    SetVisibility(ESlateVisibility::Collapsed);

    SaveMenu->AddToViewport(101);
}

void UMainMenuWidget::OnOptionsButtonClicked()
{

}

void UMainMenuWidget::OnQuitButtonClicked()
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	UKismetSystemLibrary::QuitGame(GetWorld(), PlayerController, EQuitPreference::Quit, false);
}