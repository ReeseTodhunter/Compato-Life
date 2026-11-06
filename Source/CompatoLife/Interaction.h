// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "WaypointComponent.h"
#include "Interaction.generated.h"

/**
 * 
 */
UCLASS()
class COMPATOLIFE_API UInteraction : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction|Animations")
	TObjectPtr<UAnimSequence> InteractionAnimation = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction|Animations")
	TObjectPtr<UAnimSequence> ReceivingInteractionAnimation = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction|Waypoint")
	EWaypointType WaypointType{};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction|Offsets")
	FVector InteractionOffset = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction|Offsets")
	FVector ReceivingInteractionOffset = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction|Rewards")
	float XPGain = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction|Rewards")
	float ChemistryGain = 0.0f;
};
