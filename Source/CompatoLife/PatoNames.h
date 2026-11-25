// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PatoNames.generated.h"

/**
 * 
 */
UCLASS()
class COMPATOLIFE_API UPatoNames : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pato Names")
	TArray<FString> Names;
};
