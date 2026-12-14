// Fill out your copyright notice in the Description page of Project Settings.


#include "PatoInfoWidget.h"

#include "Pato.h"
#include "PatoNeeds.h"
#include "PlayerPawn.h"
#include "InventoryPanel.h"

#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Components/ProgressBar.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"

void UPatoInfoWidget::NativeConstruct()
{
    Super::NativeConstruct();

    PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

    CloseButton->OnClicked.AddDynamic(this, &UPatoInfoWidget::OnCloseButtonClicked);
    EvictButton->OnClicked.AddDynamic(this, &UPatoInfoWidget::OnEvictButtonClicked);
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

    CharismaBar->SetText(FText::AsNumber(Stats.Charisma));
    CreativityBar->SetText(FText::AsNumber(Stats.Creativity));
    DexterityBar->SetText(FText::AsNumber(Stats.Dexterity));
    ResillienceBar->SetText(FText::AsNumber(Stats.Resilience));
    InteligenceBar->SetText(FText::AsNumber(Stats.Intelligence));
    PatoName->SetText(FText::FromString(SelectedPato->GetName()));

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

    UpdateCircularBar(HungerBar, Needs->GetNeedAmount(EPatoNeed::Hunger) / 100.0f);
    UpdateCircularBar(EnergyBar, Needs->GetNeedAmount(EPatoNeed::Energy) / 100.0f);
    UpdateCircularBar(SocialBar, Needs->GetNeedAmount(EPatoNeed::Social) / 100.0f);
    UpdateCircularBar(FunBar, Needs->GetNeedAmount(EPatoNeed::Boredom) / 100.0f);
    UpdateCircularBar(HappinessBar, Needs->GetHappiness() / 100.0f);
}

void UPatoInfoWidget::OnCloseButtonClicked()
{
    if (IsValid(SelectedPato) && SelectedPato->GetPatoState() == EPatoState::SELECTED)
    {
        SelectedPato->SetPatoState(EPatoState::IDLE);
    }

	SelectedPato->GetInventoryPanelRef()->ToggleInventory(false);

    if (APlayerPawn* PlayerPawn = Cast<APlayerPawn>(PC->GetPawn()))
        PlayerPawn->SetPlayerState(EPlayerState::UNLOCKED);

	PC->GetPawn()->SetActorLocation(OldPos);

    Cast<APlayerPawn>(PC->GetPawn())->SetIsBlockSelected(false);
    Cast<APlayerPawn>(PC->GetPawn())->SetIsPatoSelected(false);

    RemoveFromParent();
}

void UPatoInfoWidget::OnEvictButtonClicked()
{
    SelectedPato->SetPatoState(EPatoState::LEAVING);
}

void UPatoInfoWidget::UpdateCircularBar(UImage* Indicator, float CurrentValue)
{
    if (!IsValid(Indicator) || CurrentValue >= 1.0f)
        return;

    UMaterialInstanceDynamic* Material = Indicator->GetDynamicMaterial();

    if (!IsValid(Material))
        return;

    Material->SetScalarParameterValue(TEXT("Percentage"), CurrentValue);
}