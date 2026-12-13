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
class UBorder;
class UTextBlock;
class UWrapBox;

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
	void ClearAllWrapBoxes();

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
	UBorder* WrapBox1;

	UPROPERTY(meta = (BindWidget))
	UBorder* WrapBox2;

	UPROPERTY(meta = (BindWidget))
	UBorder* WrapBox3;

	UPROPERTY(meta = (BindWidget))
	UBorder* WrapBox4;

	UPROPERTY(meta = (BindWidget))
	UBorder* WrapBox5;

	UPROPERTY(meta = (BindWidget))
	UBorder* WrapBox6;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* WrapBox1Text;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* WrapBox2Text;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* WrapBox3Text;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* WrapBox4Text;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* WrapBox5Text;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* WrapBox6Text;

	UPROPERTY(meta = (BindWidget))
	UWrapBox* InventoryWrapBox1;

	UPROPERTY(meta = (BindWidget))
	UWrapBox* InventoryWrapBox2;

	UPROPERTY(meta = (BindWidget))
	UWrapBox* InventoryWrapBox3;

	UPROPERTY(meta = (BindWidget))
	UWrapBox* InventoryWrapBox4;

	UPROPERTY(meta = (BindWidget))
	UWrapBox* InventoryWrapBox5;

	UPROPERTY(meta = (BindWidget))
	UWrapBox* InventoryWrapBox6;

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
