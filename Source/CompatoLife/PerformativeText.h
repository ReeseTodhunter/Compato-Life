// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/TextBlock.h"
#include "PerformativeText.generated.h"

//Forward Declaration
class USettingsSubsystem;

UCLASS()
class COMPATOLIFE_API UPerformativeText : public UTextBlock
{
	GENERATED_BODY()
	
    public:

        // Forward Designer property changes to the Slate widget.
        virtual void SynchronizeProperties() override;

    protected:

        virtual TSharedRef<SWidget> RebuildWidget() override;

        virtual void ReleaseSlateResources(bool bReleaseChildren) override;

        //====================================================================
        //======================Variable Declaration==========================
        //====================================================================

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Text | Juice")
        bool AnimateLetters = false;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Text | Juice", meta = (ClampMin = "0.0"))
        float MovementAmount = 1.5f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Text | Juice", meta = (ClampMin = "0.0"))
        float MovementSpeed = 0.75f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Text | Juice")
        float LetterOffset = 0.5f;

        UPROPERTY()
        TWeakObjectPtr<USettingsSubsystem> SettingsSubsystem;

        UPROPERTY()
        bool GlobalAnimationsEnabled = false;

        UFUNCTION()
        void HandleTextAnimateChanged(bool Enabled);
};
