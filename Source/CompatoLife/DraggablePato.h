// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "DraggablePato.generated.h"

//Forward Declarations
class USceneComponent;
class USkeletalMeshComponent;
class UCapsuleComponent;
class APlayerController;
class APatoManager;
class APato;
class ABlock;

//Setup enum
UENUM(BlueprintType)
enum class EDraggablePatoState : uint8
{
	PAUSED,
	MOVING_TO_QUEUE,
	DRAGGING,
	DROPPED
};

UCLASS()
class COMPATOLIFE_API ADraggablePato : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ADraggablePato();

	//====================================================================
	//==========================Public functions==========================
	//====================================================================

	UFUNCTION(BlueprintCallable, Category = "Pato")
	USkeletalMeshComponent* GetPatoMesh() const;

	UFUNCTION(BlueprintCallable, Category = "Pato")
	void SetLinkedPato(APato* Pato);

	UFUNCTION(BlueprintCallable, Category = "Pato")
	APato* GetLinkedPato() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Movement")
	void MovePato(float DeltaTime, FVector Target);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Movement")
	void SetTargetLocation(FVector Target);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Movement")
	void SetState(EDraggablePatoState State);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Movement")
	EDraggablePatoState GetState() const;
	
	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Dragging")
	void StartDragging();

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Dragging")
	void StopDragging();

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Dragging")
	void AddToBlock(ABlock* Block);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Dragging")
	bool GetMousePlaneIntersection(FVector& OutIntersection);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Dragging")
	void SetPatoManager(APatoManager* Manager);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//====================================================================
	//=======================Component Declaration========================
	//====================================================================
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USkeletalMeshComponent> PatoMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCapsuleComponent> HitBox;

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Reference")
	TObjectPtr<APatoManager> PatoManager = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Reference")
	TObjectPtr<APato> LinkedPato = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Dragging")
	EDraggablePatoState CurrentState = EDraggablePatoState::MOVING_TO_QUEUE;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Movement")
	float MoveSpeed = 600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Movement")
	float CurrentVelocity = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Movement")
	FVector CurrentLocation = FVector(0.0f, 0.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Movement")
	FVector TargetLocation = FVector(0.0f, 0.0f, 0.0f);

	APlayerController* PlayerController = nullptr;

	bool bIsDragging = false;

	FVector DragOffset = FVector::ZeroVector;

	float DragPlaneY = 0.0f;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
