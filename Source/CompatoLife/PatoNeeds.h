// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PatoNeeds.generated.h"

class EFurnitureType;

UENUM(BlueprintType)
enum class EPatoNeed : uint8
{
	Hunger,
	Boredom,
	Social,
	Energy
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class COMPATOLIFE_API UPatoNeeds : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPatoNeeds();

	//====================================================================
	//==========================Public functions==========================
	//====================================================================

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Initialise")
	void CalculateNeeds(float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Initialise")
	void UpdateNeeds(float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Initialise")
	void SetNeed(EPatoNeed Need, float Amount);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Initialise")
	float GetNeed(EPatoNeed Need) const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Initialise")
	TMap<EPatoNeed, float> GetNeeds() const;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================
	UPROPERTY(EditAnywhere, Category = "Pato Variables|Needs")
	const float MAX_NEED = 100;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|Needs")
	TMap<EPatoNeed, float> NeedAmounts;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|Needs")
	TMap<EPatoNeed, float> DecayAmounts;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|Needs")
	TMap<EPatoNeed, EFurnitureType> FurnitureTypeForNeed;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
