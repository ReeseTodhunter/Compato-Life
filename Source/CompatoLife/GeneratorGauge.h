// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GeneratorGauge.generated.h"

UCLASS()
class COMPATOLIFE_API AGeneratorGauge : public AActor
{
	GENERATED_BODY()
	
	public:	
		// Sets default values for this actor's properties
		AGeneratorGauge();

		//====================================================================
		//==========================Public functions==========================
		//====================================================================



	protected:
		// Called when the game starts or when spawned
		virtual void BeginPlay() override;

		//====================================================================
		//=======================Component Declaration========================
		//====================================================================

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		TObjectPtr<USceneComponent> Root;

		UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
		TObjectPtr<UStaticMeshComponent> GeneratorGaugeMesh;

		//====================================================================
		//======================Variable Declaration==========================
		//====================================================================



	public:	
		// Called every frame
		virtual void Tick(float DeltaTime) override;

};
