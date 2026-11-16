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
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interaction|Animations")
	TObjectPtr<UAnimSequence> InteractionAnimation = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interaction|Animations")
	TObjectPtr<UAnimSequence> ReceivingInteractionAnimation = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interaction|Waypoint")
	EWaypointType WaypointType;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interaction|Offsets")
	FVector2D InteractionOffset = FVector2D::ZeroVector;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interaction|Offsets")
	FVector2D ReceivingInteractionOffset = FVector2D::ZeroVector;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interaction|Rewards")
	float CashAmtGain = 0.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interaction|Rewards")
	float ChemistryGain = 0.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interaction|Seen")
	bool HasSeen = false;
};
