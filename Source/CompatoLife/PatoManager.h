// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PatoManager.generated.h"

class APato;
class ABlock;
class ADraggablePato;
class UInteraction;
class UItemDefinition;
class AGridManager;

UCLASS()
class COMPATOLIFE_API APatoManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APatoManager();

	UFUNCTION(BlueprintCallable, Category = "Pato|Spawn")
	void SetGridManager(AGridManager* Grid);

	UFUNCTION(BlueprintCallable, Category = "Pato|Spawn")
	void SpawnPato();

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	void SetPatoList(TArray<APato*> Patos);

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	void AddToPatoList(APato* Pato);

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	TArray<APato*> GetPatoList() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	void RemoveFromPatoList(APato* Pato);

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	void ClearPatoList();

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	TArray<ADraggablePato*> GetPatoQueue() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	void AddToPatoQueue(ADraggablePato* DraggablePato);

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	void RemoveFromPatoQueue(ADraggablePato* DraggablePato);

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	void ClearPatoQueue();

	UFUNCTION(BlueprintCallable, Category = "Interaction")
	UInteraction* GetInteraction(const APato* Pato, const APato* Target, const ABlock* Block) const;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato", meta = (ExposeOnSpawn = "true"))
	TObjectPtr<AGridManager> GridManager;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pato")
	TSubclassOf<APato> PatoClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pato")
	TSubclassOf<ADraggablePato> DraggablePatoClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato")
	TArray<UMaterialInterface*> Materials;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	TArray<TObjectPtr<APato>> PatoList;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	TArray<TObjectPtr<ADraggablePato>> QueuingPatos;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	FVector SpawnLocation = FVector(2000.0f,-500.0f,0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	FVector QueueLocation = FVector(200.0f, -500.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	float QueueOffset = 50.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Iteraction")
	TArray<TObjectPtr<UInteraction>> NeutralInteractions = {};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Iteraction")
	TArray<TObjectPtr<UInteraction>> GoodInteractions = {};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Iteraction")
	TArray<TObjectPtr<UInteraction>> BadInteractions = {};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Iteraction")
	TMap<TObjectPtr<UItemDefinition>, TObjectPtr<UInteraction>> SpecialInteractions = {};

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
