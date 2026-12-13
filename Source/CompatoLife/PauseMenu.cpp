// Fill out your copyright notice in the Description page of Project Settings.


#include "PauseMenu.h"

#include "SaveMenu.h"
#include "OptionsMenu.h"
#include "PlayerPawn.h"
#include "LevelManager.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"

void UPauseMenu::NativeConstruct()
{
	Super::NativeConstruct();

	PC = GetOwningPlayer();

	if (!UGameplayStatics::DoesSaveGameExist("CompatoSlot_1", 0))
		LoadButton->SetVisibility(ESlateVisibility::Collapsed);

	//Bind pause menu buttons
	ResumeButton->OnClicked.AddUniqueDynamic(this, &UPauseMenu::OnResumeClicked);
	SaveButton->OnClicked.AddUniqueDynamic(this, &UPauseMenu::OnSaveClicked);
	
	if (UGameplayStatics::DoesSaveGameExist("CompatoSlot_1", 0))
		LoadButton->OnClicked.AddUniqueDynamic(this, &UPauseMenu::OnLoadClicked);

	OptionsButton->OnClicked.AddUniqueDynamic(this, &UPauseMenu::OnOptionsClicked);
	
	MainMenuButton->OnClicked.AddUniqueDynamic(this, &UPauseMenu::OnMainMenuClicked);

	QuitButton->OnClicked.AddUniqueDynamic(this, &UPauseMenu::OnQuitClicked);

	PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(this->InputComponent))
	{
		EIC->BindAction(IA_Esc, ETriggerEvent::Started, this, &UPauseMenu::OnResumeClicked);
	}
}

void UPauseMenu::OnResumeClicked()
{
	if (!IsValid(PC))
		return;

	UGameplayStatics::SetGamePaused(GetWorld(), false);

	//Restore gameplay UI
	if (APlayerPawn* Player = Cast<APlayerPawn>(PC->GetPawn()))
		Player->RestoreGameplayUI();

	//Restore player input
	FInputModeGameAndUI InputMode;
	InputMode.SetHideCursorDuringCapture(false);

	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = true;

	RemoveFromParent();
}

void UPauseMenu::OnSaveClicked()
{
	OpenSaveMenu(ESaveMenuMode::Save);
}

void UPauseMenu::OnLoadClicked()
{
	OpenSaveMenu(ESaveMenuMode::Load);
}

void UPauseMenu::OnOptionsClicked()
{
	if (!IsValid(PC) || !OptionsMenuClass)
		return;

	UOptionsMenu* OptionsMenu = CreateWidget<UOptionsMenu>(PC, OptionsMenuClass);

	if (!IsValid(OptionsMenu))
		return;

	OptionsMenu->InitializeMenu(this);

	SetVisibility(ESlateVisibility::Collapsed);

	OptionsMenu->AddToViewport();
}

void UPauseMenu::OnMainMenuClicked()
{
	ULevelManager* LM = GetGameInstance()->GetSubsystem<ULevelManager>();

	if (!IsValid(LM))
		return;

	LM->ReturnToMainMenu();
}

void UPauseMenu::OpenSaveMenu(ESaveMenuMode Mode)
{
	if (!IsValid(PC) || !SaveMenuClass)
		return;

	USaveMenu* SaveMenu = CreateWidget<USaveMenu>(PC, SaveMenuClass);

	if (!IsValid(SaveMenu))
		return;

	FName LevelName = FName(*UGameplayStatics::GetCurrentLevelName(GetWorld(), true));

	//Setup save menu
	SaveMenu->InitializeMenu(Mode, LevelName, this);

	SetVisibility(ESlateVisibility::Collapsed);

	SaveMenu->AddToViewport(101);
}

void UPauseMenu::OnQuitClicked()
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	UKismetSystemLibrary::QuitGame(GetWorld(), PlayerController, EQuitPreference::Quit, false);
}