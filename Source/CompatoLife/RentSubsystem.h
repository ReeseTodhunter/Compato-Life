// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "RentSubsystem.generated.h"

//Forward Declaration
class ABlock;
class ULevelManager;

UCLASS()
class COMPATOLIFE_API URentSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
	public:

	//====================================================================
	//==========================Public functions==========================
	//====================================================================

	UFUNCTION()
	void Initiate();

	UFUNCTION()
	void AddBlock(ABlock* Block);

	UFUNCTION()
	void RemoveBlock(ABlock* Block);

	UFUNCTION()
	void CollectRent();

	protected:

	//====================================================================
	//=======================Variables Declaration========================
	//====================================================================

	UPROPERTY()
	TArray<ABlock*> ActiveBlock;

	UPROPERTY()
	ULevelManager* LM;

};
