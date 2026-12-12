// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InputAction.h"
#include "GeneratorMinigame.generated.h"

//Forward Declarations
class UMinigameSubsystem;
class AGeneratorButton;
class UCompatoSaveGame;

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
	void OnLeftClickGeneratorButton();

	UFUNCTION()
	void StartGame();

	UFUNCTION()
	void ResolveGame();

	UFUNCTION()
	UPrimitiveComponent* GetHitComponent();

	UFUNCTION()
	void OnLeftClickStarted();

	UFUNCTION()
	void OnLeftClickCompleted();

	UFUNCTION()
	void DragFuse();

	UFUNCTION()
	void GeneratorSaveData(UCompatoSaveGame* Save) const;
	
	UFUNCTION()
	void InitializeGenerator(UCompatoSaveGame* Save);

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

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> GaugeMesh;

	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	//TObjectPtr<UStaticMeshComponent> PanelMesh;

	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	//TObjectPtr<UStaticMeshComponent> FuseMesh1;

	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	//TObjectPtr<UStaticMeshComponent> FuseMesh2;

	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	//TObjectPtr<UStaticMeshComponent> InfFuseMesh;

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generator|Minigame")
	float GeneratorTickSize = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generator|Minigame")
	float TickRate = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generator|Minigame")
	float CurrentTick;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generator|References")
	TSubclassOf<AGeneratorButton> GeneratorButtonClass;

	UPROPERTY()
	TObjectPtr<UMinigameSubsystem> MinigameSubsystem;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generator|Button Location")
	FVector ButtonSpawnLocation = FVector(0.0f, 100.0f, 100.0f);

	UPROPERTY()
	AGeneratorButton* GeneratorButton;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generator|Default Gauge Rotation")
	FVector DefaultGaugeRotation = FVector(0.0f, 110.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generator|Max Gauge Rotation")
	FVector MaxGaugeRotation = FVector(0.0f, -110.0f, 0.0f);

	UPROPERTY()
	float CurrentRotation;

	//UPROPERTY()
	//bool Fuse1Blown = false;

	//UPROPERTY()
	//bool Fuse2Blown = false;

	//UPROPERTY()
	//bool IsDragging = false;

	UPROPERTY()
	APlayerController* PC;

	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generator|Input")
	//TObjectPtr<UInputAction> IA_LeftClick;

	//UPROPERTY(Transient)
	//TObjectPtr<UStaticMeshComponent> DraggedFuse = nullptr;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
