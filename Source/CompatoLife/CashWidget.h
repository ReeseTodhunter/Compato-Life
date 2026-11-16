// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/TextBlock.h"
#include "Blueprint/UserWidget.h"
#include "CashWidget.generated.h"

/**
 * 
 */
UCLASS()
class COMPATOLIFE_API UCashWidget : public UUserWidget
{
	GENERATED_BODY()
   
    public:
        UFUNCTION(BlueprintCallable, Category = "CashWidget|UI")
        void UpdateText(const FText& UpdatedText);

    protected:

        virtual void NativeConstruct() override;

        UPROPERTY(meta = (BindWidget))
        UTextBlock* CashCounter;

};
