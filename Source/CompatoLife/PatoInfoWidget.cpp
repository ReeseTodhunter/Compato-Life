// Fill out your copyright notice in the Description page of Project Settings.


#include "PatoInfoWidget.h"

void UPatoInfoWidget::NativeConstruct()
{
    Super::NativeConstruct();


}

void UPatoInfoWidget::SetWidgetVisibility(bool Visible)
{
    SetVisibility(Visible ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
}