// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenuWidget.h"

#include "LevelManager.h"

#include "Kismet/GameplayStatics.h"
#include "Components/Button.h"

void UMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	NewGame->OnClicked.AddDynamic(this, &UMainMenuWidget::OnNewGameButtonClicked);
	LoadGame->OnClicked.AddDynamic(this, &UMainMenuWidget::OnLoadGameButtonClicked);
	Options->OnClicked.AddDynamic(this, &UMainMenuWidget::OnOptionsButtonClicked);
	Quit->OnClicked.AddDynamic(this, &UMainMenuWidget::OnQuitButtonClicked);
}

void UMainMenuWidget::OnNewGameButtonClicked()
{

}

void UMainMenuWidget::OnLoadGameButtonClicked()
{
    ULevelManager* LM = GetGameInstance()->GetSubsystem<ULevelManager>();

    if (!IsValid(LM))
        return;

    if (!LM->LoadGame())
    {
        UE_LOG(LogTemp, Warning, TEXT("No save game found!"));
        return;
    }

    if (GameplayLevelName.IsNone())
        return;

    UGameplayStatics::OpenLevel(this, GameplayLevelName);
}


void UMainMenuWidget::OnOptionsButtonClicked()
{

}

void UMainMenuWidget::OnQuitButtonClicked()
{

}