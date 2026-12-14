// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SaveMenu.generated.h"

//Forward Declarations
class UButton;
class UTextBlock;
class UInputAction;
class UConfirmationWidget;

UENUM(BlueprintType)
enum class ESaveMenuMode : uint8
{
	Save,
	Load
};

UCLASS()
class COMPATOLIFE_API USaveMenu : public UUserWidget
{
	GENERATED_BODY()
	
    public:

        //====================================================================
        //=======================Public Functions=============================
        //====================================================================

        UFUNCTION()
        void InitializeMenu(ESaveMenuMode Mode, FName LevelName, UUserWidget* PreviousMenu);

        UFUNCTION()
        void RefreshSlots();

        UFUNCTION()
        void SelectSlot(int32 SlotIndex);

        UFUNCTION()
        void OnSlot1Clicked();

        UFUNCTION()
        void OnSlot2Clicked();

        UFUNCTION()
        void OnSlot3Clicked();

        UFUNCTION()
        void OnSlot4Clicked();

        UFUNCTION()
        void OnSlot5Clicked();

        UFUNCTION()
        void OnBackClicked();

        UFUNCTION(BlueprintCallable)
        void ConfirmOverwrite();

        UFUNCTION(BlueprintCallable)
        void CancelOverwrite();

    protected:

        virtual void NativeConstruct() override;

        //====================================================================
        //=======================Variable Declaration=========================
        //====================================================================

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<UButton> Slot1;

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<UButton> Slot2;

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<UButton> Slot3;

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<UButton> Slot4;

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<UButton> Slot5;

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<UButton> BackButton;

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<UTextBlock> MenuTitle;

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<UTextBlock> StatusText;

        UPROPERTY()
        ESaveMenuMode CurrentMode = ESaveMenuMode::Load;

        UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
        TObjectPtr<UInputAction> IA_Esc;

        UPROPERTY()
        FName GameplayLevelName;

        UPROPERTY()
        TObjectPtr<UUserWidget> ParentMenu;

        UPROPERTY()
        int32 PendingOverwriteSlot = 0;

        UPROPERTY()
        APlayerController* PC;

        UPROPERTY(EditDefaultsOnly, Category = "UI")
        TSubclassOf<UConfirmationWidget> ConfirmationWidgetClass;

        UPROPERTY()
        TObjectPtr<UConfirmationWidget> ConfirmationWidget;

    private:
};
