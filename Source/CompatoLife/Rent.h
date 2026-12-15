// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Rent.generated.h"

//Forward Declaration
class ABlock;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class COMPATOLIFE_API URent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	URent();

	//====================================================================
	//==========================Public functions==========================
	//====================================================================

	UFUNCTION()
	void DisplayRent();

	UFUNCTION()
	float GetCurrentRent(bool ReturnBaseRent = false);

	UFUNCTION()
	float GetRentTimer() { return RentTimer; };

	UFUNCTION()
	void SetRentTimer(float Timer);

	UFUNCTION()
	void SetRent(float RoomScore);

	UFUNCTION()
	void ResetRent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rent|Base Rent")
	int32 BaseRent = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rent|Base Rent")
	int32 DefaultBaseRent = 100;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rent|Pato Happiness")
	float CurrentRent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rent|Pato Happiness")
	float Happiness = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rent|Current Rent Timer")
	float RentTimer;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rent|Default Rent Timer")
	FIntPoint DefaultRentTimer = FIntPoint(150,350);

	UPROPERTY()
	ABlock* ParentBlock;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
