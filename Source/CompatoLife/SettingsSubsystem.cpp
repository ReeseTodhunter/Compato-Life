// Fill out your copyright notice in the Description page of Project Settings.

#include "SettingsSubsystem.h"
#include "CompatoSaveGame.h"

#include "Sound/SoundClass.h"
#include "Sound/SoundMix.h"
#include "Kismet/GameplayStatics.h"

void USettingsSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);

    LoadSettings();
}

void USettingsSubsystem::SetMasterVolume(float Value)
{
    MasterVolume = FMath::Clamp(Value, 0.0f, 1.0f);
}

void USettingsSubsystem::SetMusicVolume(float Value)
{
    MusicVolume = FMath::Clamp(Value, 0.0f, 1.0f);
}

void USettingsSubsystem::SetSFXVolume(float Value)
{
    SFXVolume = FMath::Clamp(Value, 0.0f, 1.0f);
}

void USettingsSubsystem::InitializeAudio(USoundMix* Mix, USoundClass* Master, USoundClass* Music, USoundClass* SFX)
{
    if (!IsValid(Mix) || !IsValid(Master) || !IsValid(Music) || !IsValid(SFX))
        return;

    UGameplayStatics::SetSoundMixClassOverride(this, Mix, Master, MasterVolume, 1.0f, 0.0f, true);
    UGameplayStatics::SetSoundMixClassOverride(this, Mix, Music, MusicVolume, 1.0f, 0.0f, true);
    UGameplayStatics::SetSoundMixClassOverride(this, Mix, SFX, SFXVolume, 1.0f, 0.0f, true);
}

void USettingsSubsystem::SaveSettings()
{
    UCompatoSaveGame* Save = Cast<UCompatoSaveGame>(UGameplayStatics::CreateSaveGameObject(UCompatoSaveGame::StaticClass()));

    if (!IsValid(Save))
        return;

    Save->SavedSettings.MasterVolume = MasterVolume;
    Save->SavedSettings.MusicVolume = MusicVolume;
    Save->SavedSettings.SFXVolume = SFXVolume;
    Save->SavedSettings.TextAnimated = TextAnimated;

    UGameplayStatics::SaveGameToSlot(Save, TEXT("GameSettings"), 0);
}

void USettingsSubsystem::LoadSettings()
{
    if (!UGameplayStatics::DoesSaveGameExist(TEXT("GameSettings"), 0))
        return;

    UCompatoSaveGame* Save = Cast<UCompatoSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("GameSettings"), 0));

    if (!IsValid(Save))
        return;

    MasterVolume = FMath::Clamp(Save->SavedSettings.MasterVolume, 0.0f, 1.0f);
    MusicVolume = FMath::Clamp(Save->SavedSettings.MusicVolume, 0.0f, 1.0f);
    SFXVolume = FMath::Clamp(Save->SavedSettings.SFXVolume, 0.0f, 1.0f);
    SetTextAnimated(Save->SavedSettings.TextAnimated);
}

void USettingsSubsystem::SetTextAnimated(bool Value)
{
    if (TextAnimated == Value)
        return;

    TextAnimated = Value;

    //Notify all subscribed text widgets
    OnUIAnimationsChanged.Broadcast(TextAnimated);
}