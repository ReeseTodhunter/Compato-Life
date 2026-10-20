// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ST_PatoStats.h"
#include "Pato.generated.h"

//Forward Declarations
class USceneComponent;
class UStaticMeshComponent;
class UCapsuleComponent;
class ABlock;

UCLASS()
class COMPATOLIFE_API APato : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	APato();

	//====================================================================
	//==========================Public functions==========================
	//====================================================================

	UFUNCTION(BlueprintCallable, Category = "Pato|Initialise")
	void Init(ABlock* Block);

	UFUNCTION(BlueprintCallable, Category = "Pato|Stats")
	FST_PatoStats GetPatoStats() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Compatibility")
	int32 CalculateCompatibilityWithPato(const APato* OtherPato) const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Compatibility")
	float GetSimilarityScoreWithPato(const FST_PatoStats& OtherPatoStats) const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Compatibility")
	float GetTraitSimilarityScore(const int32 TraitA = 0, const int32 TraitB = 0) const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Compatibility")
	float GetComplimentaryScoreWithPato(const FST_PatoStats& OtherPatoStats) const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Compatibility")
	float GetTraitComplimentaryScore(const int32 PatoATraitA = 0, const int32 PatoATraitB = 0, const int32 PatoBTraitA = 0, const int32 PatoBTraitB = 0) const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	TMap<TObjectPtr<APato>, int32> SetupInteraction(const TArray<APato*> Patos) const;

protected:
	//Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//====================================================================
	//=======================Component Declaration========================
	//====================================================================
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCapsuleComponent> HitBox;

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Reference")
	TObjectPtr<ABlock> Home = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Traits")
	FST_PatoStats PatoTraits;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Reference")
	TArray<TObjectPtr<APato>> NeighbourPatos;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Interaction")
	TMap<TObjectPtr<APato>, int32> InteractionTarget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Interaction")
	float TimeTillInteraction = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Interaction")
	float MaxTimeTillInteraction = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Interaction")
	float MinTimeTillInteraction = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	float MoveSpeed = 600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	float ThresholdDistance = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	FVector CurrentLocation = FVector(0.0f, 0.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	FVector TargetLocation = FVector(0.0f, 0.0f, 0.0f);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	//virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
