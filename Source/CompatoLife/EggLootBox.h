// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemDefinition.h"
#include "InputAction.h"
#include "EggLootBox.generated.h"

//Forward Declaration
class USceneComponent;
class UStaticMeshComponent;
class ULevelManager;

UCLASS()
class COMPATOLIFE_API AEggLootBox : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEggLootBox();

	//====================================================================
	//=======================Public Functions=============================
	//====================================================================
	UFUNCTION(BlueprintCallable, Category = "Egg")
	void InitializeEgg(UItemDefinition* ItemDefinition);

	void OnLeftClickStarted();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//====================================================================
	//=======================Component Declaration========================
	//====================================================================
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> EggMesh;

	//====================================================================
	//=======================Variable Declaration=========================
	//====================================================================
	
	APlayerController* PC;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Egg")
	TObjectPtr<UItemDefinition> DroppedItem = nullptr;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> IA_LeftClick;

	int32 BreakClicks;

	int32 ClicksPerformed = 0;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
