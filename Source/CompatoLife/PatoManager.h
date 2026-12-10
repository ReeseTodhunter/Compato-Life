// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PatoManager.generated.h"

//Forward Declaration
class APato;
class ABlock;
class UInteraction;
class UItemDefinition;
class AGridManager;
class UPatoNames;
class UCompatoSaveGame;
class AOutsideWaypoint;
struct FSavedPato;

UCLASS()
class COMPATOLIFE_API APatoManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APatoManager();

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Spawn")
	void SetGridManager(AGridManager* Grid);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Spawn")
	void SpawnPato(AOutsideWaypoint* Waypoint = nullptr);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Spawn")
	bool AddToBlock(APato* Pato, ABlock* Block);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Management")
	void SetPatoList(TArray<APato*> Patos);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Management")
	void AddToPatoList(APato* Pato);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Management")
	TArray<APato*> GetPatoList() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Management")
	void RemoveFromPatoList(APato* Pato);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Management")
	void ClearPatoList();

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Management")
	TArray<APato*> GetPatoQueue() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Management")
	void AddToPatoQueue(APato* Pato);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Management")
	void RemoveFromPatoQueue(APato* Pato);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Management")
	void ClearPatoQueue();

	UFUNCTION(BlueprintCallable, Category = "Interaction")
	UInteraction* GetInteraction(const APato* Pato, const APato* Target, const ABlock* Block) const;

	UFUNCTION(BlueprintCallable, Category = "Dragging")
	UAnimSequence* GetDraggingAnimation()const;

	UFUNCTION(BlueprintCallable, Category = "Naming")
	FString GetRandomPatoName() const;

	UFUNCTION()
	void DespawnPatoAndLeaveQueue();

	UFUNCTION()
	void SetPatoColorAndEye(APato* Pato, int32 ColorID, int32 EyeID);

	UFUNCTION()
	void PatoSaveData(UCompatoSaveGame* Save);

	UFUNCTION()
	void RestoreSavedPatoData(APato* Pato, const FSavedPato& SavedPato);

	UFUNCTION()
	void RestoreSavedPatos(UCompatoSaveGame* Save);

	UFUNCTION()
	void FindOutsideWaypoints();

	UFUNCTION()
	void RandomisePato(APato* Pato);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid", meta = (ExposeOnSpawn = "true"))
	TObjectPtr<AGridManager> GridManager;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Names")
	TObjectPtr<UPatoNames> PatoNameData;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pato")
	TSubclassOf<APato> PatoClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato")
	TArray<UMaterialInterface*> Materials;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato")
	TArray<UMaterialInterface*> AvailableMaterials;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	TArray<TObjectPtr<APato>> PatoList;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	TArray<TObjectPtr<APato>> QueuingPatos;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	FVector SpawnLocation = FVector(2000.0f,-500.0f,0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	FVector QueueLocation = FVector(200.0f, -500.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pato")
	FVector QueueLeaveLocation = FVector(0.0f, -2000.0f, 45.0f);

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

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimSequence> GrabbedAnimation = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Eye Materials")
	TArray<UMaterialInterface*> EyeMaterials;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Queue|Timer")
	float PatoSpawnTimer;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Queue|Timer")
	float PatoLeaveTimer;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Queue|Timer")
	FVector2D MinMaxRandomSpawnTimer = FVector2D(30.0f, 90.0f);

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Queue|Timer")
	FVector2D MinMaxRandomLeaveTimer = FVector2D(20.0f, 40.0f);

	UPROPERTY()
	TArray<FTimerHandle> InSpawnOffsetTimers;

	UPROPERTY()
	int32 NextPatoID = 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Waypoints")
	TArray<TObjectPtr<AOutsideWaypoint>> SpawnWaypoints;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Waypoints")
	TArray<TObjectPtr<AOutsideWaypoint>> OutsideWaypoints;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pato")
	int32 NumPatosToSpawnAtStart = 20;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
