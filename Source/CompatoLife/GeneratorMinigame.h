// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InputAction.h"
#include "GeneratorMinigame.generated.h"

//Forward Declarations
class UMinigameSubsystem;

UCLASS()
class COMPATOLIFE_API AGeneratorMinigame : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGeneratorMinigame();

	//====================================================================
	//==========================Public functions==========================
	//====================================================================

	UFUNCTION()
	void OnLeftClick();

	UFUNCTION()
	void ResolveGame();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//====================================================================
	//=======================Component Declaration========================
	//====================================================================

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> GeneratorMesh;

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================

	UPROPERTY(EditAnywhere, Category = "Block|Input")
	TObjectPtr<UInputAction> IA_LeftClick;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generator|Minigame")
	float GeneratorTickSize = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generator|Minigame")
	float TickRate = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generator|Minigame")
	float CurrentTick;

	UPROPERTY()
	TObjectPtr<UMinigameSubsystem> MinigameSubsystem;

	UPROPERTY()
	APlayerController* PC;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
