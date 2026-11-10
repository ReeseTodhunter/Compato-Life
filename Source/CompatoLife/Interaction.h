// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Interaction.generated.h"

/**
 * 
 */
UCLASS()
class COMPATOLIFE_API UInteraction : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Iteraction")
	float XPGain = 0.0f;
};
