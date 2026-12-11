// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Patocon.generated.h"

//Forward Declarations
class UTextBlock;
class UImage;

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

		UFUNCTION()
		void UpdateBar(float Percentage);

	protected:

		virtual void NativeConstruct() override;

		//====================================================================
		//======================Variable Declaration==========================
		//====================================================================

		UPROPERTY(meta = (BindWidget))
		UTextBlock* Emoticon;

		UPROPERTY(meta = (BindWidget))
		UImage* NeedBar;
};
