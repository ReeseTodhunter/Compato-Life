// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ST_PatoStats.h"
#include "Pato.generated.h"

//Forward Declarations
class USceneComponent;
class USkeletalMeshComponent;
class UCapsuleComponent;
class ABlock;
class UItemDefinition;
class UInventory;
class UWaypointComponent;
class APatoManager;
class UInteraction;

//Setup enum
UENUM(BlueprintType)
enum class EPatoState : uint8
{
	PAUSED,
	SPAWNED,
	DRAGGING,
	IDLE,
	RETURN_HOME,
	INTERACTING,
	SELECTED,
	MINIGAME
};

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
	void Init();

	UFUNCTION(BlueprintCallable, Category = "Pato|Initialise")
	void SetPatoManager(APatoManager* Manager);

	UFUNCTION(BlueprintCallable, Category = "Pato|Initialise")
	USkeletalMeshComponent* GetPatoMesh() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Stats")
	FST_PatoStats GetPatoStats() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Stats")
	void SetPatoCompatibility(APato* Pato, const int32 Compatibility);

	UFUNCTION(BlueprintCallable, Category = "Pato|Stats")
	void UpdatePatoChemistry(APato* Pato, const int32 ChemistryGain);

	UFUNCTION(BlueprintCallable, Category = "Pato|Spawning")
	void SetHomeBlock(ABlock* Block);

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

	UFUNCTION(BlueprintCallable, Category = "Pato|Idle")
	FVector GetWanderTarget() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Idle")
	float GetCurrentVelocity() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Movement")
	void MovePato(float DeltaTime, FVector Target);

	UFUNCTION(BlueprintCallable, Category = "Pato|Movement")
	void MoveToWaypoint(float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "Pato|Movement")
	void Wander(float DeltaTime, bool UseWanderWaitTimer);

	UFUNCTION(BlueprintCallable, Category = "Pato|Movement")
	void MoveToBlock(ABlock* Block);

	UFUNCTION(BlueprintCallable, Category = "Pato|Movement")
	void ChangeRoom(float DeltaTime, ABlock* TargetRoom);

	UFUNCTION(BlueprintCallable, Category = "Pato|Movement")
	UWaypointComponent* GetCurrentWaypoint() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Movement")
	void SetCurrentWaypoint(UWaypointComponent* Waypoint);

	UFUNCTION(BlueprintCallable, Category = "Pato|Movement")
	UWaypointComponent* GetTargetWaypoint() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Movement")
	void SetTargetWaypoint(UWaypointComponent* Waypoint);

	UFUNCTION(BlueprintCallable, Category = "Pato|Movement")
	bool RotateToFace(const FVector& Target, float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	void SetReadyToInteract(bool Ready);

	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	bool GetReadyToInteract() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	APato* SetupInteraction(const TArray<APato*> Patos);

	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	EPatoState GetPatoState() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	void SetPatoState(const EPatoState State);

	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	void FindNeighbours();
	
	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	TArray<APato*> GetNeighbours() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	void CheckCompatibilities(const TArray<APato*> Patos);

	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	void ResetInteractionTimer();

	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	void SetInteraction(UInteraction* Interaction);

	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	void SetTargetPato(APato* Target);

	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	APato* GetTargetPato() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	FVector GetCurrentLocation() const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	TArray<APato*> SortPatosByCompatibility(const TArray<APato*> Patos) const;

	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	void RunInteraction(UAnimSequenceBase* Animation);

	UFUNCTION(BlueprintCallable, Category = "Pato|Interaction")
	void EndInteraction(bool IsTarget);

	UFUNCTION(BlueprintCallable, Category = "Pato|Idle")
	void SetTargetLocation(FVector Target);

	UFUNCTION(BlueprintCallable, Category = "Pato|Items")
	void ReceiveItem(UItemDefinition* Item);

	UFUNCTION(BlueprintCallable, Category = "Pato|Items")
	TArray<UItemDefinition*> GetEquippedItems() const;

protected:
	//Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//====================================================================
	//=======================Component Declaration========================
	//====================================================================
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USkeletalMeshComponent> PatoMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCapsuleComponent> HitBox;

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato")
	EPatoState CurrentState = EPatoState::SPAWNED;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Reference")
	TObjectPtr<ABlock> Home = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Reference")
	TObjectPtr<APatoManager> PatoManager = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Reference")
	TObjectPtr<UInventory> InventoryReference = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Traits")
	FST_PatoStats PatoTraits;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Interaction")
	bool ReadyToInteract = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Interaction")
	TObjectPtr<UInteraction> TargetInteraction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Interaction")
	TArray<TObjectPtr<APato>> NeighbourPatos;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Interaction")
	float InteractionTimer = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Interaction")
	APato* TargetPato = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Interaction")
	float TimeTillInteraction = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Interaction")
	float MaxTimeTillInteraction = 30.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Interaction")
	float MinTimeTillInteraction = 15.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Interaction")
	TObjectPtr<ABlock> CurrentBlock = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Interaction")
	TObjectPtr<ABlock> TargetBlock = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Interaction")
	int32 ChanceToInteractWithLowCompatibility = 50;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	float MoveSpeed = 600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	float MinWanderWaitTime = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	float MaxWanderWaitTime = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	float WanderWaitTimer = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	float ThresholdDistance = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	FVector CurrentLocation = FVector(0.0f, 0.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	FVector TargetLocation = FVector(0.0f, 0.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Movement")
	float CurrentVelocity = 0.0f;




	UPROPERTY(BlueprintReadWrite, Category = "Pato|Movement")
	TObjectPtr<UWaypointComponent> CurrentWaypoint;

	UPROPERTY(BlueprintReadWrite, Category = "Pato|Movement")
	TArray<TObjectPtr<UWaypointComponent>> WaypointPath;

	UPROPERTY(BlueprintReadWrite, Category = "Pato|Movement")
	TObjectPtr<UWaypointComponent> TargetWaypoint;




	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Items")
	TObjectPtr<UItemDefinition> HeadSlot;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Items")
	TObjectPtr<UItemDefinition> TorsoSlot;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato|Items")
	TObjectPtr<UItemDefinition> LegSlot;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	//virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
