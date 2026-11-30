// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PatoEye.generated.h"

//Forward Declarations
class APato;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class COMPATOLIFE_API UPatoEye : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPatoEye();

	//====================================================================
	//==========================Public functions==========================
	//====================================================================

	UFUNCTION()
	void Setup();

	UFUNCTION()
	void StartBlink();

	UFUNCTION()
	void FinishBlink();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================

	UPROPERTY(EditAnywhere, Category = "Timer")
	float RandomBlinkTimer;

	UPROPERTY(EditAnywhere, Category = "Timer")
	FVector2D MinMaxRandomTimer = FVector2D(1.0f, 5.0f);

	UPROPERTY(EditAnywhere, Category = "Pato")
	APato* PatoRef;

	UPROPERTY(EditAnywhere, Category = "Pato")
	UMaterialInstanceDynamic* EyeMat;

	UPROPERTY()
	FTimerHandle InBlinkTimer;

	UPROPERTY()
	bool BlinkActive = false;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
