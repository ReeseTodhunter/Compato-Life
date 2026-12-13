// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "BaseRentWidget.generated.h"


UCLASS()
class COMPATOLIFE_API UBaseRentWidget : public UUserWidget
{
	GENERATED_BODY()

    public:

        //====================================================================
        //=======================Public Functions=============================
        //====================================================================

        UFUNCTION(BlueprintCallable, Category = "CashWidget|UI")
        void UpdateText(const FText& UpdatedText);

    protected:

        //====================================================================
        //=======================Variable Declaration=========================
        //====================================================================

        virtual void NativeConstruct() override;

        UPROPERTY(meta = (BindWidget))
        UTextBlock* BaseRent;
};
