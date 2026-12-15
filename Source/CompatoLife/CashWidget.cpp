// Fill out your copyright notice in the Description page of Project Settings.


#include "CashWidget.h"

void UCashWidget::NativeConstruct()
{
    Super::NativeConstruct();

}

void UCashWidget::UpdateText(const FText& UpdatedText)
{
    if (IsValid(CashCounter))
        CashCounter->SetText(UpdatedText);
}