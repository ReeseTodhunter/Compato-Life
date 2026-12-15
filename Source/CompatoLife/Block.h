// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InputAction.h"
#include "ItemTypes.h"
#include "Block.generated.h"

//Forward declaration
class USceneComponent;
class UStaticMeshComponent;
class USpotLightComponent;
class UNiagaraSystem;
class UNiagaraComponent;

class APato;
class AGridManager;
class UWaypointComponent;
class UMinigameSubsystem;
class ULevelManager;
class UBreakerMinigame;
class UTrashMinigame;
class UBackButtonWidget;
class UFurnitureData;
class AFurniture;
class URent;

struct FSavedBlock;

//Setup enum
UENUM(BlueprintType)
enum class EMinigameType : uint8
{
	BlockBreaker,
	BlockTrash,
	AptDumpster,
	AptGenerator,
	None
};

UENUM(BlueprintType)
enum class EBlockStatus : uint8
{
	Minigame,
	Buy,
	Rent,
	Needy,
	Empty,
	None
};

UCLASS()
class COMPATOLIFE_API ABlock : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABlock();

	//====================================================================
	//==========================Public functions==========================
	//====================================================================

	UFUNCTION(BlueprintCallable, Category = "Block|Pato")
	APato* GetPato() const;

	UFUNCTION(BlueprintCallable, Category = "Block|Neighbour")
	TArray<ABlock*> FindNeighbours();

	UFUNCTION(BlueprintCallable, Category = "Block|Pato")
	FVector GetRandomPositionInBlock() const;

	UFUNCTION(BlueprintCallable, Category = "Block")
	void InitializeBlock(int32 InBlockID, FIntPoint InGridPos, AGridManager* InGridManager);

	UFUNCTION(BlueprintCallable, Category = "Block|Grid")
	FIntPoint GetGridPos() const { return GridPos; }

	UFUNCTION(BlueprintCallable, Category = "Block|Grid")
	void SetGridPos(FIntPoint NewGridPos) { GridPos = NewGridPos; }

	UFUNCTION(BlueprintCallable, Category = "Block|Grid")
	bool GetIsOwned() { return IsOwned; }
	
	UFUNCTION(BlueprintCallable, Category = "Block|Grid")
	void SetIsOwned(bool Status, int32 NewBlockCost);

	UFUNCTION(BlueprintCallable, Category = "Block|Neighbour")
	TArray<ABlock*> GetNeighbours() const;

	UStaticMeshComponent* GetBlockMesh() const { return BlockMesh; }

	UFUNCTION(BlueprintCallable, Category = "Block|Pato")
	FVector GetExitPosition() const;

	UFUNCTION(BlueprintCallable, Category = "Block|Pato")
	void AddPatoToBlock(APato* NewPato);

	UFUNCTION(BlueprintCallable, Category = "Block|Waypoint")
	UWaypointComponent* GetRandomWaypoint(UWaypointComponent* CurrentWaypoint = nullptr) const;

	UFUNCTION(BlueprintCallable, Category = "Block|Waypoint")
	FVector GetRandomWaypointPosition(UWaypointComponent* TargetWaypoint) const;

	UFUNCTION(BlueprintCallable, Category = "Block|Waypoint")
	FVector GetRandomWaypointInnerPosition(UWaypointComponent* TargetWaypoint) const;

	UFUNCTION(BlueprintCallable, Category = "Block|Waypoint")
	UWaypointComponent* GetDoorWaypoint() const;

	UFUNCTION(BlueprintCallable, Category = "Block|Waypoint")
	TArray<UWaypointComponent*> GetWaypointPath(UWaypointComponent* StartWaypoint, UWaypointComponent* TargetWaypoint) const;

	UFUNCTION(BlueprintCallable, Category = "Block|Waypoint")
	UWaypointComponent* GetWaypointOfType(EWaypointType Type) const;

	UFUNCTION(BlueprintCallable, Category = "Block|Waypoint")
	FVector GetWaypointPosition(UWaypointComponent* Waypoint, FVector2D Offset = FVector2D::ZeroVector) const;

	UFUNCTION()
	UInputAction* GetIA_LeftClick() const { return IA_LeftClick; };

	UFUNCTION()
	void OnLeftClick();

	UFUNCTION()
	void MinigameZoom(FVector ZoomLocation);

	UFUNCTION()
	void InitializeMinigames();

	UFUNCTION()
	bool StartRandomMinigame();

	UFUNCTION()
	void SetSelfMinigameViewActive(bool MinigameStatus);

	UFUNCTION()
	bool GetSelfMinigameViewActive() const { return SelfMinigameViewActive; };

	UFUNCTION()
	void OnGeneratorRepaired();

	UFUNCTION()
	void ToggleBlockStatus();

	UFUNCTION()
	void UpdateBlockStatusMesh(EBlockStatus Status);

	UFUNCTION()
	void ExitMinigame();

	UFUNCTION()
	bool GetBlockStatusActive() { return BlockStatusActive; };

	UFUNCTION()
	EMinigameType GetActiveMinigame() const { return ActiveMinigame; };

	UFUNCTION()
	void SetActiveMinigame(EMinigameType Minigame);

	UFUNCTION()
	UStaticMeshComponent* GetBreakerBoardMesh() const { return BreakerBoardMesh.Get(); };

	UFUNCTION()
	void StartHover(UMaterialInstanceDynamic* OverlayMat);

	UFUNCTION()
	void EndHover();

	UFUNCTION(BlueprintCallable, Category = "Block|Furniture")
	void AddFurniture(UFurnitureData* Data, bool ReturnItem = false);

	UFUNCTION()
	void CollectRent(float RentAmt);

	UFUNCTION(BlueprintCallable, Category = "Block|Light")
	void SetLightOn(bool LightIsOn);

	UFUNCTION(BlueprintCallable, Category = "Block|Light")
	bool GetLightOn() const;

	UFUNCTION()
	int32 GetBlockID() const { return BlockID; }

	UFUNCTION()
	EBlockStatus GetCurrentBlockStatus() const { return CurrentBlockStatus; }

	UFUNCTION()
	float GetTimeTillMinigame() const { return TimeTillMinigame; }

	UFUNCTION()
	float GetRentTimer();

	UFUNCTION()
	void SetRentTimer(float Timer);

	//UFUNCTION()
	void SaveFurnitureData(FSavedBlock& SavedBlock) const;

	//UFUNCTION()
	void RestoreSavedData(const FSavedBlock& SavedBlock, int32 SaveVersion, bool HasGeneratorOutage);

	UFUNCTION()
	int32 GetFurnitureScore(EFurnitureType Type);

	UFUNCTION()
	int32 GetRoomScore();

	UFUNCTION()
	void SpawnFX(FVector SpawnLocation, UNiagaraSystem* Effect, FVector Scale = FVector(1.0f), bool AutoDestroy = true);

	UFUNCTION()
	void DestroyFX(UNiagaraComponent* Effect);

	UFUNCTION()
	UNiagaraComponent* GetActiveFX() const { return ActiveFX; }

	UFUNCTION()
	void ResetBlock();

	UFUNCTION()
	URent* GetRentComponent() const { return RentComponent; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//====================================================================
	//=======================Component Declaration========================
	//====================================================================

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BlockMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBreakerMinigame> Breaker;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UTrashMinigame> TrashC;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BreakerBoardMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TArray<TObjectPtr<UStaticMeshComponent>> BreakerSwitchMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BlockStatusMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<URent> RentComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USpotLightComponent> Light;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> LightBlocker;

	//====================================================================
	//======================Variable Declaration==========================
	//====================================================================

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Grid")
	int32 BlockID = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Grid")
	FIntPoint GridPos = FIntPoint(0, 0);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Grid")
	bool IsSelected = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Grid")
	bool IsOwned = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Grid")
	TObjectPtr<AGridManager> GridManager = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Pato")
	TObjectPtr<APato> Pato = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Neighbours")
	TArray<TObjectPtr<ABlock>> NeighbouringBlocks;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Neighbours")
	TArray<FIntPoint> NeighbourOffsets;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Pato")
	float FloorOffset = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Pato")
	FVector ExitPos = FVector(0.0f, 0.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Pato")
	FVector2D RoomUpperBounds = FVector2D(0.0f, 0.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Pato")
	FVector2D RoomLowerBounds = FVector2D(0.0f, 0.0f);

	UPROPERTY(BlueprintReadWrite, Category = "Block|Waypoint")
	TArray<TObjectPtr<UWaypointComponent>> Waypoints = {};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Minigame")
	FIntPoint MinigameTimerRange = FIntPoint(30, 60);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Minigame")
	float TimeTillMinigame = 5.0f;

	UPROPERTY(EditAnywhere, Category = "Block|Input")
	TObjectPtr<UInputAction> IA_LeftClick;

	UPROPERTY()
	APlayerController* PC;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Minigame")
	bool BlockStatusActive = false;

	UPROPERTY(EditAnywhere, Category = "Block|Minigame")
	TMap<EMinigameType, FVector> CameraOffset;

	UPROPERTY()
	EMinigameType ActiveMinigame = EMinigameType::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Block|Minigame")
	bool SelfMinigameViewActive = false;

	UPROPERTY()
	UBackButtonWidget* BackButtonWidget;

	UPROPERTY(EditDefaultsOnly, Category = "Block|UI")
	TSubclassOf<UBackButtonWidget> ButtonWidgetClass;

	UPROPERTY()
	FVector OldPos;

	UPROPERTY(EditDefaultsOnly, Category = "Block|Status")
	TMap<EBlockStatus, TObjectPtr<UStaticMesh>> BlockStatusMeshes;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Block|Furniture")
	TSubclassOf<AFurniture> FurnitureClass;

	UPROPERTY(EditDefaultsOnly, Category = "Block|Furniture")
	TArray<TObjectPtr<UFurnitureData>> Boxes;

	UPROPERTY(EditDefaultsOnly, Category = "Block|Furniture")
	TArray<TObjectPtr<UFurnitureData>> DefaultFurniture;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Block|Furniture")
	TArray<TObjectPtr<AFurniture>> Furniture;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Block|Furniture")
	TArray<TObjectPtr<UMaterialInterface>> WallpaperMaterials;

	UPROPERTY()
	UMinigameSubsystem* MG;

	UPROPERTY()
	EBlockStatus CurrentBlockStatus = EBlockStatus::None;

	UPROPERTY()
	FIntPoint MinigameRewardRange = FIntPoint(25, 100);

	UPROPERTY()
	ULevelManager* LM;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Block|Furniture")
	int32 RoomScore = 0;

	UPROPERTY()
	float ElapsedTime = 0.0f;

	UPROPERTY()
	float RandomSeed = 10.0f;

	UPROPERTY()
	FVector BlockStatusBaseLocation;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BlockMaterial;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effects")
	TObjectPtr<UNiagaraSystem> CoinEffect = nullptr;

	UPROPERTY()
	TObjectPtr<UNiagaraComponent> ActiveFX;

	UPROPERTY(EditDefaultsOnly, Category = "Audio")
	TObjectPtr<USoundBase> MoneySoundEffect;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
