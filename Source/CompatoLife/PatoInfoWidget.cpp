// Fill out your copyright notice in the Description page of Project Settings.


#include "PatoInfoWidget.h"

#include "Pato.h"
#include "PatoNeeds.h"
#include "PlayerPawn.h"

#include "Components/ProgressBar.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

void UPatoInfoWidget::NativeConstruct()
{
    Super::NativeConstruct();

    PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

    CloseButton->OnClicked.AddDynamic(this, &UPatoInfoWidget::OnCloseButtonClicked);
}

void UPatoInfoWidget::SetWidgetVisibility(bool Visible)
{
    SetVisibility(Visible ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
}

void UPatoInfoWidget::InitializeWidget(APato* Pato)
{
    SelectedPato = Pato;

    if (APlayerPawn* PlayerPawn = Cast<APlayerPawn>(PC->GetPawn()))
        PlayerPawn->SetPlayerState(EPlayerState::LOCKED);

    const FST_PatoStats Stats = SelectedPato->GetPatoStats();

    CharismaBar->SetPercent(Stats.Charisma / 10.0f);
    CreativityBar->SetPercent(Stats.Creativity / 10.0f);
    DexterityBar->SetPercent(Stats.Dexterity / 10.0f);
    ResillienceBar->SetPercent(Stats.Resilience / 10.0f);
    InteligenceBar->SetPercent(Stats.Intelligence / 10.0f);

    OldPos = PC->GetPawn()->GetActorLocation();

	FVector CameraLocation = SelectedPato->GetActorLocation() + FVector(0.0f, 10.0f, 50.0f);

	PC->GetPawn()->SetActorLocation(CameraLocation);
}

void UPatoInfoWidget::UpdateAllBars()
{
    if (!IsValid(SelectedPato))
        return;

    UPatoNeeds* Needs = SelectedPato->GetPatoNeeds();

    if (!IsValid(Needs))
        return;

    HungerBar->SetPercent(Needs->GetNeedAmount(EPatoNeed::Hunger) / 100.0f);
    EnergyBar->SetPercent(Needs->GetNeedAmount(EPatoNeed::Energy) / 100.0f);
    SocialBar->SetPercent(Needs->GetNeedAmount(EPatoNeed::Social) / 100.0f);
    FunBar->SetPercent(Needs->GetNeedAmount(EPatoNeed::Boredom) / 100.0f);
	HappinessBar->SetPercent(Needs->GetHappiness() / 100.0f);   
}

void UPatoInfoWidget::OnCloseButtonClicked()
{
    SelectedPato->SetPatoState(EPatoState::IDLE);

    if (APlayerPawn* PlayerPawn = Cast<APlayerPawn>(PC->GetPawn()))
        PlayerPawn->SetPlayerState(EPlayerState::UNLOCKED);

	PC->GetPawn()->SetActorLocation(OldPos);

    RemoveFromParent();
}