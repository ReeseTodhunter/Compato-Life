// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BackButtonWidget.generated.h"

//Forward Declaration
class ABlock;
class UButton;

UCLASS()
class COMPATOLIFE_API UBackButtonWidget : public UUserWidget
{
	GENERATED_BODY()

    public:

        UPROPERTY()
        ABlock* ParentBlock;

    protected:

        virtual void NativeConstruct() override;

        UPROPERTY(meta = (BindWidget))
        UButton* ExitButton;

        UFUNCTION()
        void OnExitButtonPressed();
};
