// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ItemTypes.h"

#include "PatoNeeds.generated.h"

//Forward Declarations
struct FST_PatoStats;
class ABlock;
class UPatocon;
class UWidgetComponent;

UENUM(BlueprintType)
enum class EPatoNeed : uint8
{
	Hunger,
	Boredom,
	Social,
	Energy,
	None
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
	void CalculateNeeds(FST_PatoStats PatoStats, ABlock* Block, EFurnitureType FurnitureType);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Initialise")
	void UpdateNeeds(float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Initialise")
	void DecayNeed(float DeltaTime, EPatoNeed Need);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Initialise")
	void SetNeed(EPatoNeed Need, float Amount);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Initialise")
	float GetNeedAmount(EPatoNeed Need) const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Initialise")
	TMap<EPatoNeed, float> GetNeedAmounts() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Initialise")
	bool HasEmptyNeed() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Modify")
	void AddNeed(EPatoNeed Need, float Amount);

	UFUNCTION()
	TArray<EPatoNeed> GetEmptyNeeds() const;

	UFUNCTION()
	void ResetLeaveTimer();

	UFUNCTION()
	float GetDecayRate(EPatoNeed Need);

	UFUNCTION()
	float GetHappiness() const { return Happiness; };

	UFUNCTION()
	void SetHappiness(float NewHappiness);

	UFUNCTION()
	void RandomPatocon(EPatoNeed ActivatedNeed = EPatoNeed::None);

	UFUNCTION()
	void SpawnPatocon(FText Text, float Time);

	UFUNCTION()
	UWidgetComponent* GetPatoconComponent() const { return PatoconComponent; };

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================
	UPROPERTY(EditAnywhere, Category = "Pato Variables|Needs")
	float MAX_NEED = 100;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|Needs")
	TMap<EPatoNeed, float> NeedAmounts;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|Needs")
	TMap<EPatoNeed, float> DecayRates;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|Needs")
	TMap<EPatoNeed, EFurnitureType> FurnitureTypeForNeed;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|HomeBlock")
	ABlock* Home;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|LeaveTimer")
	float DefaultLeaveTimer = 180.0f;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|LeaveTimer")
	float CurrentLeaveTimer = 180.0f;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|Needs")
	float Happiness = 100.0f;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|References")
	TSubclassOf<UPatocon> PatoconWidgetClass;

	UPROPERTY()
	UWidgetComponent* PatoconComponent;

	UPROPERTY()
	float PatoconTimer = 0.0f;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|Patocon")
	FVector2D PatoconCooldownRange = FVector2D(3.0f, 7.0f);

	UPROPERTY()
	float PatoconCooldownRemaining = 0.0f;

	UPROPERTY()
	bool PatoconVisible = false;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|Patocon")
	float PatoconThreshold = 0.35f;

	UPROPERTY()
	EPatoNeed ActiveNeed;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};
