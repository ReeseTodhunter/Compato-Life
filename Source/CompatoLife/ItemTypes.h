// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */
class COMPATOLIFE_API ItemTypes
{
public:
	ItemTypes();
	~ItemTypes();
};

UENUM(BlueprintType)
enum class EItemType : uint8
{
	Head,
	Torso,
	Legs,
	Special
};
