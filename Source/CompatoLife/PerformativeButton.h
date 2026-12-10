// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Button.h"
#include "Containers/Ticker.h"
#include "PerformativeButton.generated.h"

UCLASS()
class COMPATOLIFE_API UPerformativeButton : public UButton
{
	GENERATED_BODY()
	
    protected:
        virtual TSharedRef<SWidget> RebuildWidget() override;

        UFUNCTION()
        virtual void ReleaseSlateResources(bool bReleaseChildren) override;

        //====================================================================
        //======================Variable Declaration==========================
        //====================================================================

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Button | Juice", meta = (ClampMin = "1.0"))
        float HoverScale = 1.04f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Button | Juice", meta = (ClampMin = "0.0"))
        float HoverMovementAmount = 1.0f;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Button | Juice", meta = (ClampMin = "0.0"))
        float HoverFrequency = 3.0f;

		UPROPERTY()
        float HoverTime = 0.0f;

        UPROPERTY()
        float ReleasePop = 0.0f;

        UPROPERTY()
        bool bIsHovered = false;

        UPROPERTY()
        bool bIsPressed = false;

        UPROPERTY()
		float CurrentScale = 1.0f;

    private:

        //====================================================================
        //==========================Private functions=========================
        //====================================================================

        UFUNCTION()
        void HandleHovered();

        UFUNCTION()
        void HandleUnhovered();

        UFUNCTION()
        void HandlePress();

        UFUNCTION()
        void HandleRelease();

        UFUNCTION()
        bool UpdateAnimation(float DeltaTime);

        FTSTicker::FDelegateHandle AnimationTickHandle;
};
