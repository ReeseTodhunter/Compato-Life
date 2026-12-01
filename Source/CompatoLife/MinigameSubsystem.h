// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MinigameSubsystem.generated.h"

//Setup enum
UENUM(BlueprintType)
enum class EAptMinigameType : uint8
{
	Dumpster,
	Generator,
	None
};

UCLASS()
class COMPATOLIFE_API UMinigameSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
	public:

	//====================================================================
	//==========================Public functions==========================
	//====================================================================

	UFUNCTION(BlueprintCallable, Category = "MinigameSubsystem")
	bool GetIsMinigameZoomedIn() const { return IsMinigameZoomedIn; };

	UFUNCTION(BlueprintCallable, Category = "MinigameSubsystem")
	void SetIsMinigameZoomedIn(bool Status);

	UFUNCTION()
	bool GetIsAptMinigameActive() const { return IsAptMinigameActive; };

	UFUNCTION()
	void SetIsAptMinigameActive(bool Status);

	UFUNCTION()
	EAptMinigameType GetActiveAptMinigame() { return ActiveAptMinigame; };

	UFUNCTION()
	void ResetActiveAptMinigame();

	UFUNCTION()
	void StartGroupMinigame(EAptMinigameType MinigameType);
	
	protected:

	//====================================================================
	//=======================Variables Declaration========================
	//====================================================================

	UPROPERTY()
	bool IsMinigameZoomedIn = false;

	UPROPERTY()
	bool IsAptMinigameActive = false;

	UPROPERTY()
	EAptMinigameType ActiveAptMinigame = EAptMinigameType::None;
};
