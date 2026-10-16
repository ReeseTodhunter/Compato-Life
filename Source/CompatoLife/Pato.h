// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Pato.generated.h"

//Forward Declarations
class USceneComponent;
class UStaticMeshComponent;
class UCapsuleComponent;

UCLASS()
class COMPATOLIFE_API APato : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	APato();

protected:
	//Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//Components
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCapsuleComponent> HitBox;

	//Variables
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	float MoveSpeed = 600.0f;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
