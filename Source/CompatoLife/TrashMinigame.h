// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InputAction.h"
#include "TrashMinigame.generated.h"

//Forward Declaration
class ABlock;
class ATrashItem;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class COMPATOLIFE_API UTrashMinigame : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UTrashMinigame();

	//====================================================================
	//==========================Public Function===========================
	//====================================================================

	UFUNCTION()
	bool StartGame(APato* Pato);

	UFUNCTION()
	bool GetIsMinigameActive() { return IsMinigameActive; };

	UFUNCTION()
	void OnLeftClick();

	UFUNCTION()
	void ResolveGame();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	//====================================================================
	//=======================Variables Declaration========================
	//====================================================================
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trash|TrashMeshes")
	TArray<TObjectPtr<UStaticMesh>> TrashMeshes;

	UPROPERTY()
	TObjectPtr<UInputAction> IA_LeftClick;

	UPROPERTY()
	TArray<TObjectPtr<ATrashItem>> SpawnedMeshes;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trash|TrashMeshes")
	TSubclassOf<ATrashItem> TrashItemClass;

	UPROPERTY()
	ABlock* ParentBlock;

	UPROPERTY()
	bool IsMinigameActive = false;

	UPROPERTY()
	float ZOffset = 50.0f;

	UPROPERTY()
	APlayerController* PC;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
