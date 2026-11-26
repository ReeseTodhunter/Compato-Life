// Fill out your copyright notice in the Description page of Project Settings.

#include "PatoStatsWidget.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"

void UPatoStatsWidget::UpdateStats(const FString& Name, int32 Charisma, int32 Creativity, int32 Dexterity, int32 Intelligence, int32 Resilience)
{
    PatoNameText->SetText(FText::FromString(Name));

    CharismaStatBar->SetPercent(FMath::Clamp(Charisma / 10.0f, 0.0f, 1.0f));
    CreativityStatBar->SetPercent(FMath::Clamp(Creativity / 10.0f, 0.0f, 1.0f));
    DexterityStatBar->SetPercent(FMath::Clamp(Dexterity / 10.0f, 0.0f, 1.0f));
    IntelligenceStatBar->SetPercent(FMath::Clamp(Intelligence / 10.0f, 0.0f, 1.0f));
    ResilienceStatBar->SetPercent(FMath::Clamp(Resilience / 10.0f, 0.0f, 1.0f));
}