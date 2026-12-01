// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenuWidget.h"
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

}


void UMainMenuWidget::OnOptionsButtonClicked()
{

}

void UMainMenuWidget::OnQuitButtonClicked()
{

}