// Fill out your copyright notice in the Description page of Project Settings.

#include "PatoStatsWidget.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"
#include "Components/ProgressBar.h"

void UPatoStatsWidget::UpdateStats(const FString& Name, int32 Charisma, int32 Creativity, int32 Dexterity, int32 Intelligence, int32 Resilience)
{
    PatoNameText->SetText(FText::FromString(Name));

    CharismaStatBar->SetText(FText::AsNumber(Charisma));
	CharismaBorder->SetBrushColor(StatColor(Charisma));

    CreativityStatBar->SetText(FText::AsNumber(Creativity));
    CreativityBorder->SetBrushColor(StatColor(Creativity));

    DexterityStatBar->SetText(FText::AsNumber(Dexterity));
    DexterityBorder->SetBrushColor(StatColor(Dexterity));
    
    IntelligenceStatBar->SetText(FText::AsNumber(Intelligence));
    IntelligenceBorder->SetBrushColor(StatColor(Intelligence));
    
    ResilienceStatBar->SetText(FText::AsNumber(Resilience));
    ResilienceBorder->SetBrushColor(StatColor(Resilience));
}

FLinearColor UPatoStatsWidget::StatColor(int32 StatValue)
{
    if (StatValue == 10)
        return FLinearColor::FromSRGBColor(FColor::FromHex(TEXT("66C5CC"))); // Blue

    else if (StatValue >= 7)
        return FLinearColor::FromSRGBColor(FColor::FromHex(TEXT("87C55F"))); // Green

	else if (StatValue >= 4)
        return FLinearColor::FromSRGBColor(FColor::FromHex(TEXT("F6CF71"))); // Yellow
	else if (StatValue >= 1)
		return FLinearColor::FromSRGBColor(FColor::FromHex(TEXT("F89C74"))); // Red
	else
		return FLinearColor::FromSRGBColor(FColor::FromHex(TEXT("FE88B1"))); // Pink
}