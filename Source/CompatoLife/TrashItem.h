// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TrashItem.generated.h"

//Forward declaration
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class COMPATOLIFE_API ATrashItem : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATrashItem();

	//====================================================================
	//==========================Public Function===========================
	//====================================================================

	UFUNCTION()
	void SetStaticMeshComponent(UStaticMesh* Mesh);

	UFUNCTION()
	void SetBaseLocation(FVector Location);


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//====================================================================
	//=======================Component Declaration========================
	//====================================================================

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Trash;

	//====================================================================
	//=======================Variables Declaration========================
	//====================================================================

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TrashItem")
	float BobSpeed = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TrashItem")
	float BobAmp = 5.0f;

	UPROPERTY()
	float ElapsedTime = 0.0f;

	UPROPERTY()
	float RandomSeed;

	UPROPERTY()
	FVector BaseLocation = FVector(7.0f, -90.0f, 220.0f);
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
