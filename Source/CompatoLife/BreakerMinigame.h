// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BreakerMinigame.generated.h"


//Forward Declaration
class UStaticMeshComponent;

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

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
