// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InputAction.h"
#include "BreakerMinigame.generated.h"

//Forward Declaration
class UStaticMeshComponent;
class APato;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class COMPATOLIFE_API UBreakerMinigame : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UBreakerMinigame();

	//====================================================================
	//==========================Public Function===========================
	//====================================================================

	void InitializeBreaker(UStaticMeshComponent* BoardMesh, const TArray<UStaticMeshComponent*>& SwitchMeshes);

	bool InitializeGame(APato* Pato);

	bool SetupInitialFlips();

	bool GetIsMinigameActive() { return IsMinigameActive; };

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	//====================================================================
	//=======================Variables Declaration========================
	//====================================================================

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_LeftClick;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Breaker")
	TObjectPtr<UStaticMeshComponent> BreakerBoardMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Breaker")
	TArray<TObjectPtr<UStaticMeshComponent>> BreakerSwitchMesh;

	TMap<TObjectPtr<UStaticMeshComponent>, bool> BreakerState;

	TArray<TObjectPtr<UStaticMeshComponent>> BreakerSequence;

	bool IsMinigameActive = false;

	APlayerController* PC;

	int32 CurrentSwitchIndex = 0;

	FTimerHandle FlipTimer;

	//====================================================================
	//========================Protected Functions=========================
	//====================================================================

	void FlipNextSwitch();

	void OnLeftClickStarted();

	void ResolveGame();

	void SwitchFlip(TObjectPtr<UStaticMeshComponent> HitBreakerSwitch);

	void CheckFlipValidity(TObjectPtr<UStaticMeshComponent> HitBreakerSwitch);

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
