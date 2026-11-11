// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MinigameSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class COMPATOLIFE_API UMinigameSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	

	public:

	//====================================================================
	//=======================Variables Declaration========================
	//====================================================================

	UFUNCTION(BlueprintCallable, Category = "MinigameSubsystem")
	bool GetIsAnyMinigameActive() const { return IsAnyMinigameActive; };

	UFUNCTION(BlueprintCallable, Category = "MinigameSubsystem")
	void SetIsAnyMinigameActive(bool Status);
	
	//====================================================================
	//=======================Variables Declaration========================
	//====================================================================

	UPROPERTY()
	bool IsAnyMinigameActive = false;
};
