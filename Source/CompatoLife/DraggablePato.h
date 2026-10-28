// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "DraggablePato.generated.h"

class USceneComponent;
class USkeletalMeshComponent;
class UCapsuleComponent;
class APato;
class ABlock;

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
	void SetLinkedPato(APato* Pato);

	UFUNCTION(BlueprintCallable, Category = "Pato")
	APato* GetLinkedPato() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Movement")
	void MovePato(float DeltaTime, FVector Target);

	UFUNCTION(BlueprintCallable, Category = "Pato|Movement")
	void SetTargetLocation(FVector Target);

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

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	TObjectPtr<APato> LinkedPato;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	float MoveSpeed = 600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	float CurrentVelocity = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	FVector CurrentLocation = FVector(0.0f, 0.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	FVector TargetLocation = FVector(0.0f, 0.0f, 0.0f);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
