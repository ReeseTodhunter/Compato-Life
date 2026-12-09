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
	Furniture,
	Food,
	Clothing
};

UENUM(BlueprintType)
enum class EFurnitureType : uint8
{
	Bed,
	Chair,
	Mirror,
	TVSet,
	TV,
	Box,
	Wallpaper
};

UENUM(BlueprintType)
enum class EBuildingStats : uint8
{
	Charisma,
	Dexterity,
	Inteligence,
	Resillience,
	Creativity
};