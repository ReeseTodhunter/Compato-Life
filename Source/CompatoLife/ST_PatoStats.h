// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ST_PatoStats.generated.h"

//Forward declaration
class APato;

USTRUCT(BlueprintType)
struct COMPATOLIFE_API FST_PatoStats
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traits")
	int32 Charisma = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traits")
	int32 Creativity = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traits")
	int32 Intelligence = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traits")
	int32 Dexterity = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Traits")
	int32 Resilience = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maps")
	TMap<TObjectPtr<APato>, int32> Compatibility;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maps")
	TMap<TObjectPtr<APato>, int32> Chemistry;
};
