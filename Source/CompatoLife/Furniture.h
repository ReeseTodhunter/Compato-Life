// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemTypes.h"

#include "Furniture.generated.h"

//Forward Declarations
class ABlock;
class UFurnitureData;
class USceneComponent;
class UStaticMeshComponent;
class UBoxComponent;
class UFurnitureData;
class UNiagaraSystem;

UCLASS()
class COMPATOLIFE_API AFurniture : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFurniture();

	//====================================================================
	//==========================Public functions==========================
	//====================================================================

	UFUNCTION(BlueprintCallable, Category = "Furniture")
	void SetFurniture(UFurnitureData* Furniture);

	UFUNCTION(BlueprintCallable, Category = "Furniture")
	EFurnitureType GetFurnitureType() const;

	UFUNCTION(BlueprintCallable, Category = "Furniture")
	UFurnitureData* GetFurnitureData() const { return FurnitureData.Get(); };

	UFUNCTION(BlueprintCallable, Category = "Furniture")
	int32 GetFurnitureScore() const;

	UFUNCTION()
	ABlock*	GetHomeBlock() const { return Home; };

	UFUNCTION()
	FTransform GetFurnitureTransform() const { return InteractionTransform; };

	UFUNCTION()
	UAnimSequence* GetFurnitureAnimation() const { return InteractionAnimation; };

	UFUNCTION()
	void AddToConnectedFurniture(AFurniture* Furniture);

	UFUNCTION()
	void SetLockedScale(bool Locked);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//====================================================================
	//=======================Component Declaration========================
	//====================================================================
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent>  FurnitureMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> HitBox;

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	TObjectPtr<UFurnitureData> FurnitureData;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	EFurnitureType FurnitureType = EFurnitureType::Box;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Furniture")
	TArray<TObjectPtr<UMaterialInterface>> FurnitureMaterials;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	FTransform InteractionTransform;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	TObjectPtr <UAnimSequence> InteractionAnimation;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	int32 FurnitureScore;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	ABlock* Home;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	FVector CurrentScale;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	FVector OriginalScale;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	FVector TargetScale;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Furniture")
	float ScaleSpeed = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Furniture")
	bool Shrinking = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Furniture")
	TArray<TObjectPtr<AFurniture>> ConnectedFurniture;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Furniture")
	bool LockedScale = false;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
