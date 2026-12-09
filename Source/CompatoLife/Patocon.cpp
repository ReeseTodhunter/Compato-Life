// Fill out your copyright notice in the Description page of Project Settings.


#include "Patocon.h"



void UPatocon::NativeConstruct()
{
	Super::NativeConstruct();

}

void UPatocon::UpdateText(const FText& UpdatedText)
{
	Emoticon->SetText(UpdatedText);
}