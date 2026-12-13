// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SettingsSubsystem.generated.h"

//Forward Declarations
class USoundMix;
class USoundClass;

//Delegate for global UI animation changes
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTextAnimateChanged, bool, Enabled);

UCLASS()
class COMPATOLIFE_API USettingsSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

    public:

        virtual void Initialize(FSubsystemCollectionBase& Collection) override;

        //====================================================================
        //==========================Public functions==========================
        //====================================================================

        UFUNCTION(BlueprintPure, Category = "Settings|Audio")
        float GetMasterVolume() const { return MasterVolume; }

        UFUNCTION(BlueprintPure, Category = "Settings|Audio")
        float GetMusicVolume() const { return MusicVolume; }

        UFUNCTION(BlueprintPure, Category = "Settings|Audio")
        float GetSFXVolume() const { return SFXVolume; }

        UFUNCTION(BlueprintCallable, Category = "Settings|Audio")
        void SetMasterVolume(float Value);

        UFUNCTION(BlueprintCallable, Category = "Settings|Audio")
        void SetMusicVolume(float Value);

        UFUNCTION(BlueprintCallable, Category = "Settings|Audio")
        void SetSFXVolume(float Value);

        UFUNCTION()
        void InitializeAudio(USoundMix* Mix, USoundClass* Master, USoundClass* Music, USoundClass* SFX);

        UFUNCTION()
        void SaveSettings();

        UFUNCTION()
        void LoadSettings();

        UFUNCTION(BlueprintPure, Category = "Settings|UI")
        bool GetTextAnimated() const { return TextAnimated; }

        UFUNCTION(BlueprintCallable, Category = "Settings|UI")
        void SetTextAnimated(bool Value);

        //Broadcast when UI animation settings change
        UPROPERTY(BlueprintAssignable, Category = "Settings|UI")
        FOnTextAnimateChanged OnUIAnimationsChanged;

    protected:

        //====================================================================
        //======================Variable Declaration==========================
        //====================================================================

        UPROPERTY()
        float MasterVolume = 1.0f;

        UPROPERTY()
        float MusicVolume = 1.0f;

        UPROPERTY()
        float SFXVolume = 1.0f;

        UPROPERTY()
        bool TextAnimated = true;
};