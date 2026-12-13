// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OptionsMenu.generated.h"

//Forward Declarations
class USettingsSubsystem;
class USlider;
class USoundClass;
class USoundMix;
class UButton;
class UTextBlock;

UCLASS()
class COMPATOLIFE_API UOptionsMenu : public UUserWidget
{
	GENERATED_BODY()

    public:

        //====================================================================
        //==========================Public functions==========================
        //====================================================================

        UFUNCTION()
        void InitializeMenu(UUserWidget* ParentMenuRef);

        UFUNCTION()
        void OnMasterVolumeChanged(float Value);

        UFUNCTION()
        void OnMusicVolumeChanged(float Value);

        UFUNCTION()
        void OnSFXVolumeChanged(float Value);

        UFUNCTION()
        void OnTextAnimateClicked();

        UFUNCTION()
        void UpdateTextAnimateText();

        UFUNCTION()
        void OnBackClicked();

    protected:

        virtual void NativeConstruct() override;

        //====================================================================
        //======================Variable Declaration==========================
        //====================================================================

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<USlider> MasterSlider;

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<UTextBlock> MasterVolumeText;

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<USlider> MusicSlider;

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<UTextBlock> MusicVolumeText;

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<USlider> SFXSlider;

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<UTextBlock> SFXVolumeText;

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<UButton> TextAnimate;

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<UTextBlock> TextAnimateText;

        UPROPERTY(meta = (BindWidget))
        TObjectPtr<UButton> BackButton;

        UPROPERTY(EditDefaultsOnly, Category = "Audio")
        TObjectPtr<USoundMix> VolumeMix;

        UPROPERTY(EditDefaultsOnly, Category = "Audio")
        TObjectPtr<USoundClass> MasterSoundClass;

        UPROPERTY(EditDefaultsOnly, Category = "Audio")
        TObjectPtr<USoundClass> MusicSoundClass;
        
        UPROPERTY(EditDefaultsOnly, Category = "Audio")
        TObjectPtr<USoundClass> SFXSoundClass;

        UPROPERTY()
        TObjectPtr<UUserWidget> ParentMenu;

        UPROPERTY()
        TObjectPtr<USettingsSubsystem> SS;
};
