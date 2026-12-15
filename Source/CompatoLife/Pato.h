// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ST_PatoStats.h"
#include "PatoNeeds.h"
#include "Pato.generated.h"

//Forward Declarations
class USceneComponent;
class USkeletalMeshComponent;
class UCapsuleComponent;
class UWidgetComponent;
class UInventoryPanel;
class USoundBase;
class ABlock;
class AFurniture;
class UPatoEye;
class UPatoNeeds;
class UPatoInfoWidget;
class UItemDefinition;
class UInventory;
class UWaypointComponent;
class APatoManager;
class UInteraction;
class UInputAction;
class AOutsideWaypoint;

class UNiagaraSystem;
class UNiagaraComponent;

//Setup enum
UENUM(BlueprintType)
enum class EPatoState : uint8
{
	PAUSED,
	SPAWNED,
	LEAVING,
	DRAGGING,
	IDLE,
	RETURN_HOME,
	INTERACTING,
	SELECTED,
	MINIGAME,
	NEEDY,
	RENT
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

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Initialise")
	void SetPatoManager(APatoManager* Manager);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Initialise")
	USkeletalMeshComponent* GetPatoMesh() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Stats")
	void SetName(FString Name);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Stats")
	FString GetName() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Stats")
	FST_PatoStats GetPatoStats() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Stats")
	void SetPatoCompatibility(APato* Pato, const int32 Compatibility);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Stats")
	void RandomisePatoStats();

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Stats")
	void UpdatePatoChemistry(APato* Pato, const int32 ChemistryGain);

	UFUNCTION()
	void SetSavedChemistry(APato* Pato, int32 Chemistry);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Spawning")
	void SetHomeBlock(ABlock* Block);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Compatibility")
	int32 CalculateCompatibilityWithPato(const APato* OtherPato) const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Compatibility")
	float GetSimilarityScoreWithPato(const FST_PatoStats& OtherPatoStats) const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Compatibility")
	float GetTraitSimilarityScore(const int32 TraitA = 0, const int32 TraitB = 0) const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Compatibility")
	float GetComplimentaryScoreWithPato(const FST_PatoStats& OtherPatoStats) const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Compatibility")
	float GetTraitComplimentaryScore(const int32 PatoATraitA = 0, const int32 PatoATraitB = 0, const int32 PatoBTraitA = 0, const int32 PatoBTraitB = 0) const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Idle")
	FVector GetWanderTarget() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Idle")
	float GetCurrentVelocity() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Movement")
	void MovePato(float DeltaTime, FVector Target);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Movement")
	void MoveToWaypoint(float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Movement")
	void Wander(float DeltaTime, bool UseWanderWaitTimer);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Movement")
	void MoveToBlock(ABlock* Block);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Movement")
	void ReturnHome(float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Movement")
	UWaypointComponent* GetCurrentWaypoint() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Movement")
	void SetCurrentWaypoint(UWaypointComponent* Waypoint);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Movement")
	UWaypointComponent* GetTargetWaypoint() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Movement")
	void SetTargetWaypoint(UWaypointComponent* Waypoint);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Movement")
	bool RotateToFace(const FVector& Target, float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Interaction")
	void SetReadyToInteract(bool Ready);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Interaction")
	bool GetReadyToInteract() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Interaction")
	APato* SetupInteraction(APato* Pato);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Interaction")
	EPatoState GetPatoState() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Interaction")
	void SetPatoState(const EPatoState State);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Interaction")
	void FindNeighbours();
	
	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Interaction")
	TArray<APato*> GetNeighbours() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Interaction")
	void CheckCompatibility(APato* Pato);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Interaction")
	void SetInteraction(UInteraction* Interaction);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Interaction")
	void SetTargetPato(APato* Target);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Interaction")
	APato* GetTargetPato() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Interaction")
	FVector GetCurrentLocation() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Interaction")
	TArray<APato*> SortPatosByCompatibility(const TArray<APato*> Patos) const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Interaction")
	void RunInteraction(UAnimSequenceBase* Animation);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Interaction")
	void EndInteraction();

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Idle")
	void SetTargetLocation(FVector Target);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Items")
	void ReceiveItem(UItemDefinition* Item);

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Items")
	TArray<UItemDefinition*> GetEquippedItems() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Selection")
	void SelectPato();

	UFUNCTION()
	void EndPatoSelection();

	UFUNCTION()
	void CancelDragging();

	UFUNCTION()
	ABlock* GetCurrentBlock() const;

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Dragging")
	void StartDragging();

	UFUNCTION(BlueprintCallable, Category = "Pato Variables|Dragging")
	void StopDragging();

	UFUNCTION()
	void SetupEyeMat();

	UFUNCTION()
	void StartHover();

	UFUNCTION()
	void EndHover();

	UFUNCTION()
	ABlock* GetHomeBlock() const { return Home; }

	UFUNCTION()
	void SetPatoID(int32 ID);

	UFUNCTION()
	int32 GetPatoID() { return PatoID; };

	UFUNCTION()
	void SetPatoColorID(int32 ID);

	UFUNCTION()
	int32 GetPatoColorID() { return PatoColorID; };

	UFUNCTION()
	void SetPatoEyeID(int32 ID);

	UFUNCTION()
	int32 GetPatoEyeID() { return PatoEyeID; };

	UFUNCTION()
	void SetPatoTraits(FST_PatoStats Stats);

	UFUNCTION()
	void ResetPatoNeedyState();

	UFUNCTION()
	void HitFurniture(FHitResult HitResult);

	UFUNCTION()
	void UpdatePatoNeeds(EFurnitureType FurnitureType);

	UFUNCTION()
	void SetPatoNeedyPos(EPatoNeed Need);

	UFUNCTION()
	void EndAnimation();

	UFUNCTION()
	void WanderOutside(float DeltaTime);

	UFUNCTION()
	void SetCurrentOutsideWaypoint(AOutsideWaypoint* Waypoint);

	UFUNCTION()
	void SetTargetOutsideWaypoint(AOutsideWaypoint* Waypoint);

	UFUNCTION()
	void PatoLeaves(float DeltaTime);

	UFUNCTION()
	UPatoNeeds* GetPatoNeeds() const { return PatoNeeds; }

	UFUNCTION()
	EPatoNeed GetActiveNeed() const { return ActiveNeed; }

	UFUNCTION()
	UInventoryPanel* GetInventoryPanelRef() const { return InventoryPanelRef; }

	UFUNCTION()
	void SetEvicted(bool IsEvicted);

	UFUNCTION()
	bool GetEvicted() const;

	UFUNCTION()
	bool GetIsClicked() const { return PressedThisPato; };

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

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UPatoEye> PatoEye;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly,Category = "Components")
	TObjectPtr<UWidgetComponent> StatsWidget;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UPatoNeeds> PatoNeeds;

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================

	UPROPERTY()
	int32 PatoID = -1;

	UPROPERTY()
	int32 PatoColorID = -1;

	UPROPERTY()
	int32 PatoEyeID = -1;

	UPROPERTY()
	APlayerController* PlayerController;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|InputActions")
	TObjectPtr<UInputAction> IA_LeftClick;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Reference")
	TObjectPtr<ABlock> Home = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Reference")
	TObjectPtr<APatoManager> PatoManager = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Reference")
	TObjectPtr<UInventory> InventoryReference = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Traits")
	FString PatoName = TEXT("");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Traits")
	EPatoState CurrentState = EPatoState::SPAWNED;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Traits")
	FST_PatoStats PatoTraits;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Interaction")
	bool ReadyToInteract = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Interaction")
	TObjectPtr<UInteraction> TargetInteraction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Interaction")
	TArray<TObjectPtr<APato>> NeighbourPatos;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Interaction")
	float InteractionTimer = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Interaction")
	APato* TargetPato = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Interaction")
	float TimeTillInteraction = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Interaction")
	float MaxTimeTillInteraction = 30.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Interaction")
	float MinTimeTillInteraction = 15.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Interaction")
	TObjectPtr<ABlock> CurrentBlock = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Interaction")
	TObjectPtr<ABlock> TargetBlock = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Interaction")
	int32 ChanceToInteractWithLowCompatibility = 50;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Idle")
	float MinWanderWaitTime = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Idle")
	float MaxWanderWaitTime = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Idle")
	float WanderWaitTimer = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Movement")
	float MoveSpeed = 600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Movement")
	float ThresholdDistance = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Movement")
	FVector CurrentLocation = FVector(0.0f, 0.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Movement")
	FVector TargetLocation = FVector(0.0f, 0.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Movement")
	float CurrentVelocity = 0.0f;

	UPROPERTY(BlueprintReadWrite, Category = "Pato Variables|Waypoints")
	TObjectPtr<UWaypointComponent> CurrentWaypoint;

	UPROPERTY(BlueprintReadWrite, Category = "Pato Variables|Waypoints")
	TArray<TObjectPtr<UWaypointComponent>> WaypointPath;

	UPROPERTY(BlueprintReadWrite, Category = "Pato Variables|Waypoints")
	TObjectPtr<UWaypointComponent> TargetWaypoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pato Variables|Items")
	TObjectPtr<UItemDefinition> HeadSlot;

	UPROPERTY()
	bool PressCheck = false;

	UPROPERTY()
	bool PressedThisPato = false;

	UPROPERTY()
	FVector DragOffset = FVector::ZeroVector;

	FVector DragPlanePoint = FVector::ZeroVector;
	FVector DragPlaneNormal = FVector::ForwardVector;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|Dragging", meta = (ClampMin = "0.01"))
	float DragHoldSeconds = 0.2f;

	UPROPERTY()
	float DragTimer = 0.0f;

	UPROPERTY()
	EPatoState StateBeforePress = EPatoState::IDLE;

	UPROPERTY()
	EPatoState StateBeforeSelection = EPatoState::IDLE;

	UPROPERTY()
	TObjectPtr <UAnimSequence> AnimationBeforeGrab = nullptr;

	UPROPERTY()
	float CurrentAnimationTimer = 0.0f;

	UPROPERTY()
	EPatoNeed ActiveNeed = EPatoNeed::None;

	UPROPERTY()
	AFurniture* ActiveNeedFurniture;

	UPROPERTY()
	FTransform StartDragTransform;

	UPROPERTY()
	TObjectPtr<AOutsideWaypoint> CurrentOutsideWaypoint;

	UPROPERTY()
	TObjectPtr<AOutsideWaypoint> PreviousOutsideWaypoint;

	UPROPERTY()
	TObjectPtr<AOutsideWaypoint> TargetOutsideWaypoint;

	UPROPERTY()
	TObjectPtr<AOutsideWaypoint> ClaimedOutsideWaypoint = nullptr;

	UPROPERTY()
	TObjectPtr<AOutsideWaypoint> BinWaypoint = nullptr;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|Traits")
	bool Evicted = false;

	UPROPERTY(EditDefaultsOnly, Category = "Pato Variables|Audio")
	TArray<TObjectPtr<USoundBase>> ClickSounds;

	UPROPERTY(EditDefaultsOnly, Category = "Pato Variables| UI")
	TSubclassOf<UPatoInfoWidget> PatoInfoWidgetClass;

	UPROPERTY()
	UPatoInfoWidget* PatoInfoWidget;

	UPROPERTY()
	UInventoryPanel* InventoryPanelRef;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|Scaling")
	FVector TargetScale;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|Scaling")
	FVector CurrentScale;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|Scaling")
	FVector OriginalScale;

	UPROPERTY(EditAnywhere, Category = "Pato Variables|Scaling")
	float ScaleSpeed = 3.0f;

	UPROPERTY(EditAnywhere, Category = "FX")
	TObjectPtr<UNiagaraSystem> Sleepy;

	UPROPERTY(EditAnywhere, Category = "FX")
	TObjectPtr<UNiagaraSystem> MusicNotes;

	UPROPERTY(EditAnywhere, Category = "FX")
	TObjectPtr<UNiagaraSystem> Laughing;

	UPROPERTY(EditAnywhere, Category = "Overlay")
	TObjectPtr<UMaterialInterface> PatoOverlayMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> CurrentOverlayMaterial;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
