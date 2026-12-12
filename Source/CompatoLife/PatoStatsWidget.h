// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PatoStatsWidget.generated.h"

class UTextBlock;
class UBorder;

UCLASS()
class COMPATOLIFE_API UPatoStatsWidget : public UUserWidget
{
	GENERATED_BODY()

public:

    void UpdateStats(const FString& Name, int32 Charisma, int32 Creativity, int32 Dexterity, int32 Intelligence, int32 Resilience);

    FLinearColor StatColor(int32 StatValue);

protected:

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> PatoNameText;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> CharismaStatBar;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UBorder> CharismaBorder;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> CreativityStatBar;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UBorder> CreativityBorder;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> DexterityStatBar;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UBorder> DexterityBorder;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> IntelligenceStatBar;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UBorder> IntelligenceBorder;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> ResilienceStatBar;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UBorder> ResilienceBorder;
};
