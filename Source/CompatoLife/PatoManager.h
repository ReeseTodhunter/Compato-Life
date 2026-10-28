// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PatoManager.generated.h"

class APato;
class ABlock;
class DraggablePato;

UCLASS()
class COMPATOLIFE_API APatoManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APatoManager();

	UFUNCTION(BlueprintCallable, Category = "Pato|Spawn")
	APato* SpawnPato();

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	void SetPatoList(TArray<APato*> Patos);

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	void ClearPatoList();

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	void AddToPatoList(APato* Pato);

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	void AddToDraggablePatoList(ADraggablePato* Pato);

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	void RemoveFromPatoList(APato* Pato);

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	void RemoveFromDraggablePatoList(ADraggablePato* Pato);

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	TArray<APato*> GetPatoList() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	TArray<ADraggablePato*> GetDraggablePatoList() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	TArray<ADraggablePato*> GetPatoQueue() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	void AddToPatoQueue(ADraggablePato* Pato);

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	void RemoveFromPatoQueue(ADraggablePato* Pato);

	UFUNCTION(BlueprintCallable, Category = "Pato|Management")
	void ClearPatoQueue();


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pato")
	TSubclassOf<APato> PatoClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pato")
	TSubclassOf <ADraggablePato> DraggablePatoClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	TArray<TObjectPtr<APato>> PatoList;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	TArray<TObjectPtr<ADraggablePato>> DraggablePatoList;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	TArray<TObjectPtr<ADraggablePato>> QueuingPatos;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	FVector SpawnLocation;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	FVector QueueLocation;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	float QueueOffset = 30.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	APato* SpawnedPato;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
