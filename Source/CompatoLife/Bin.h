// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Bin.generated.h"

class APato;
class UBoxComponent;
class AOutsideWaypoint;

UCLASS()
class COMPATOLIFE_API ABin : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABin();

	//====================================================================
	//==========================Public functions==========================
	//====================================================================

	UFUNCTION(BlueprintCallable, Category = "Bin")
	void SetPato(APato* NewPato);

	UFUNCTION(BlueprintCallable, Category = "Bin")
	APato* GetPato() const;

	UFUNCTION(BlueprintCallable, Category = "Bin")
	void SetEvicted(bool IsEvicted);

	UFUNCTION(BlueprintCallable, Category = "Bin")
	bool GetEvicted() const;

	UFUNCTION(BlueprintCallable, Category = "Bin")
	FTransform GetPatoTransform() const;

	UFUNCTION(BlueprintCallable, Category = "Bin")
	UAnimSequence* GetPatoAnimation() const;

	UFUNCTION(BlueprintCallable, Category = "Bin")
	float GetTimer() const;

	UFUNCTION(BlueprintCallable, Category = "Bin")
	AOutsideWaypoint* GetConnectedWaypoint() const;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//====================================================================
	//=======================Component Declaration========================
	//====================================================================

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent>  BinMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> HitBox;

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Bin")
	TObjectPtr<APato> Pato = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Bin")
	bool Evicted;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Bin")
	FTransform PatoTransform;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Bin")
	TObjectPtr<UAnimSequence> PatoAnimation;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Bin")
	float Timer = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Bin")
	TObjectPtr<AOutsideWaypoint> ConnectedWaypoint;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
