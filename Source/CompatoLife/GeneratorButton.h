// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GeneratorButton.generated.h"

UCLASS()
class COMPATOLIFE_API AGeneratorButton : public AActor
{
	GENERATED_BODY()
	
	public:	
		// Sets default values for this actor's properties
		AGeneratorButton();

		//====================================================================
		//==========================Public functions==========================
		//====================================================================

		UFUNCTION()
		bool PressedButton();

		UFUNCTION()
		void ButtonReleased();

	protected:
		// Called when the game starts or when spawned
		virtual void BeginPlay() override;

		//====================================================================
		//=======================Component Declaration========================
		//====================================================================

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		TObjectPtr<USceneComponent> Root;

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		TObjectPtr<UStaticMeshComponent> GeneratorButtonMesh;

		//====================================================================
		//======================Variable Declaration==========================
		//====================================================================

		UPROPERTY()
		FVector ButtonLocation;

		UPROPERTY()
		FVector ButtonPressLocation;

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Button|Button Press Offset")
		FVector PressOffset = FVector(0.0f, 20.0f, 0.0f);

		UPROPERTY()
		bool IsButtonPressed = false;

	public:	
		// Called every frame
		virtual void Tick(float DeltaTime) override;

};
