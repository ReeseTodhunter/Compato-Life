// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseRentWidget.h"

void UBaseRentWidget::NativeConstruct()
{
	Super::NativeConstruct();

}

void UBaseRentWidget::UpdateText(const FText& UpdatedText)
{
	BaseRent->SetText(UpdatedText);
}