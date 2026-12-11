// Fill out your copyright notice in the Description page of Project Settings.


#include "Patocon.h"

#include "Components/TextBlock.h"
#include "Components/Image.h"

void UPatocon::NativeConstruct()
{
	Super::NativeConstruct();

}

void UPatocon::UpdateText(const FText& UpdatedText)
{
	Emoticon->SetText(UpdatedText);
}

void UPatocon::UpdateBar(float Percentage)
{
    if (!IsValid(NeedBar) || Percentage >= 1.0f)
    {
        UE_LOG(LogTemp, Warning, TEXT("Patocon NeedBar invalid or percentage > 1"));
        return;
    }

    UMaterialInstanceDynamic* Material = NeedBar->GetDynamicMaterial();

    if (!IsValid(Material))
    {
        UE_LOG(LogTemp, Warning, TEXT("Patocon NeedBar material invalid"));
        return;
    }

    Material->SetScalarParameterValue(TEXT("Percentage"), Percentage);
}