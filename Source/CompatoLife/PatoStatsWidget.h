// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PatoStatsWidget.generated.h"

class UTextBlock;
class UProgressBar;

UCLASS()
class COMPATOLIFE_API UPatoStatsWidget : public UUserWidget
{
	GENERATED_BODY()

public:

    void UpdateStats(
        const FString& Name,
        int32 Charisma,
        int32 Creativity,
        int32 Dexterity,
        int32 Intelligence,
        int32 Resilience
    );

protected:

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> PatoNameText;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> CharismaStatBar;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> CreativityStatBar;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> DexterityStatBar;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> IntelligenceStatBar;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> ResilienceStatBar;
};
