// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InputAction.h"
#include "BreakerMinigame.generated.h"

//Forward Declaration
class UStaticMeshComponent;
class UNiagaraSystem;
class ABlock;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class COMPATOLIFE_API UBreakerMinigame : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UBreakerMinigame();

	//====================================================================
	//==========================Public Function===========================
	//====================================================================

	UFUNCTION()
	void InitializeBreakerMinigame(UStaticMeshComponent* BoardMesh, const TArray<UStaticMeshComponent*>& SwitchMeshes);
	
	UFUNCTION()
	bool StartGame(APato* Pato);

	UFUNCTION()
	bool SetupInitialFlips();

	UFUNCTION()
	bool GetIsMinigameActive() { return IsMinigameActive; };

	UFUNCTION()
	void FlipNextSwitch();

	UFUNCTION()
	void OnLeftClick();

	UFUNCTION()
	void ResolveGame();

	UFUNCTION()
	void SpawnSparks(FVector SpawnLocation);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	//====================================================================
	//=======================Variables Declaration========================
	//====================================================================

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Breaker")
	TObjectPtr<UStaticMeshComponent> BreakerBoardMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Breaker")
	TArray<TObjectPtr<UStaticMeshComponent>> BreakerSwitchMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Breaker")
	float OffSwitchPos = 1.6f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Breaker")
	float OnSwitchPos = 0.8f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Breaker|Effects")
	TObjectPtr<UNiagaraSystem> SparksEffect = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Breaker|Effects")
	float CameraShakeIntensity = 0.8f;

	UPROPERTY()
	TObjectPtr<UInputAction> IA_LeftClick;

	UPROPERTY()
	ABlock* ParentBlock;

	UPROPERTY()
	TMap<TObjectPtr<UStaticMeshComponent>, bool> BreakerState;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> BreakerSequence;

	UPROPERTY()
	bool IsMinigameActive = false;

	UPROPERTY()
	bool IsMinigameInitialized = false;

	UPROPERTY()
	APlayerController* PC;
	
	UPROPERTY()
	int32 CurrentSwitchIndex = 0;

	UPROPERTY()
	FTimerHandle FlipTimer;

	//====================================================================
	//========================Protected Functions=========================
	//====================================================================

	void SwitchFlip(TObjectPtr<UStaticMeshComponent> HitBreakerSwitch);

	void CheckFlipValidity(TObjectPtr<UStaticMeshComponent> HitBreakerSwitch);

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
