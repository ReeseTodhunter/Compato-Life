// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "InteractionLibrary.generated.h"

//Forward Declaration
class UInteraction;
class UItemDefinition;
class APato;
class ABlock;

/**
 * 
 */
UCLASS()
class COMPATOLIFE_API UInteractionLibrary : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	UInteraction* GetInteraction(const APato* Pato, const APato* Target, const ABlock* Block) const;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Iteraction")
	TArray<TObjectPtr<UInteraction>> NeutralInteractions = {};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Iteraction")
	TArray<TObjectPtr<UInteraction>> GoodInteractions = {};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Iteraction")
	TArray<TObjectPtr<UInteraction>> BadInteractions = {};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Iteraction")
	TMap<TObjectPtr<UItemDefinition>, TObjectPtr<UInteraction>> SpecialInteractions = {};
};
