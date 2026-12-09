// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/TextBlock.h"
#include "Blueprint/UserWidget.h"
#include "Patocon.generated.h"


UCLASS()
class COMPATOLIFE_API UPatocon : public UUserWidget
{
	GENERATED_BODY()
	
	public:

		//====================================================================
		//==========================Public functions==========================
		//====================================================================
		
		UFUNCTION()
		void UpdateText(const FText& UpdatedText);

	protected:

		virtual void NativeConstruct() override;

		//====================================================================
		//======================Variable Declaration==========================
		//====================================================================

		UPROPERTY(meta = (BindWidget))
		UTextBlock* Emoticon;
};
