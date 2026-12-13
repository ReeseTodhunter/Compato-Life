// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventoryPanel.generated.h"

//Forward Declarations
class UButton;
class UWrapBox;
class UBorder;
class ULevelManager;
class UInputAction;

UCLASS()
class COMPATOLIFE_API UInventoryPanel : public UUserWidget
{
	GENERATED_BODY()
public:

	//====================================================================
	//=======================Public Functions=============================
	//====================================================================

	UFUNCTION()
	void OnInventoryButtonClicked();

	UFUNCTION()
	void OnFurnitureTabButtonClicked();

	UFUNCTION()
	void OnFoodTabButtonClicked();

	UFUNCTION()
	void ToggleInventory(bool Open);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void RefreshInventory();

	UFUNCTION()
	void OnEscapeClicked();

	UFUNCTION()
	bool GetIsInventoryOpen() const { return IsInventoryOpen; };

protected:

	virtual void NativeConstruct() override;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	//====================================================================
	//=======================Variable Declaration=========================
	//====================================================================

	//UPROPERTY(meta = (BindWidget))
	//UButton* InventoryPanelButton;

	//UPROPERTY(meta = (BindWidget))
	//UButton* FurnitureTabButton;

	//UPROPERTY(meta = (BindWidget))
	//UButton* FoodTabButton;

	UPROPERTY(meta = (BindWidget))
	UBorder* InventoryPanelBorder;

	UPROPERTY(meta = (BindWidget))
	UWrapBox* InventoryWrapBox;

	UPROPERTY(EditDefaultsOnly, Category = "Inventory|Widget")
	TSubclassOf<UUserWidget> InventoryItemWidgetClass;

	UPROPERTY()
	bool IsInventoryOpen = true;

	UPROPERTY()
	int32 LastItemCount = 0;

	UPROPERTY()
	bool IsFurnitureTabOpen = false;

	UPROPERTY()
	APlayerController* PC;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputAction> IA_Esc;

	UPROPERTY()
	ULevelManager* LM;
};
