// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemTypes.h"

#include "Furniture.generated.h"

class UFurnitureData;
class USceneComponent;
class UStaticMeshComponent;
class UBoxComponent;
class UFurnitureData;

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

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Initialise")
	void SetFurniture(UFurnitureData* Furniture);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Initialise")
	EFurnitureType GetFurnitureType() const;

	UFurnitureData* GetFurnitureData() const { return FurnitureData.Get(); };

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

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	FTransform InteractionTransform;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	TObjectPtr <UAnimSequence> InteractionAnimation;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Furniture")
	int32 FurnitureScore;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
