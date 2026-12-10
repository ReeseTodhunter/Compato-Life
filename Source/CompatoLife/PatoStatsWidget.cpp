// Fill out your copyright notice in the Description page of Project Settings.

#include "PatoStatsWidget.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"

void UPatoStatsWidget::UpdateStats(const FString& Name, int32 Charisma, int32 Creativity, int32 Dexterity, int32 Intelligence, int32 Resilience)
{
    PatoNameText->SetText(FText::FromString(Name));

    CharismaStatBar->SetText(FText::AsNumber(Charisma));
    CreativityStatBar->SetText(FText::AsNumber(Creativity));
    DexterityStatBar->SetText(FText::AsNumber(Dexterity));
    IntelligenceStatBar->SetText(FText::AsNumber(Intelligence));
    ResilienceStatBar->SetText(FText::AsNumber(Resilience));
}