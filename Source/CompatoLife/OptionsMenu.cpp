// Fill out your copyright notice in the Description page of Project Settings.


#include "OptionsMenu.h"

#include "SettingsSubsystem.h"

#include "Engine/GameInstance.h"
#include "Components/Button.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundMix.h"
#include "Kismet/GameplayStatics.h"

void UOptionsMenu::NativeConstruct()
{
    Super::NativeConstruct();

    SS = GetGameInstance()->GetSubsystem<USettingsSubsystem>();

    if (!IsValid(SS))
        return;

    float MasterVolume = SS->GetMasterVolume();
    MasterSlider->SetValue(MasterVolume);
    MasterVolumeText->SetText(FText::AsPercent(MasterVolume));

    float MusicVolume = SS->GetMusicVolume();
    MusicSlider->SetValue(MusicVolume);
    MusicVolumeText->SetText(FText::AsPercent(MusicVolume));

    float SFXVolume = SS->GetSFXVolume();
    SFXSlider->SetValue(SFXVolume);
    SFXVolumeText->SetText(FText::AsPercent(SFXVolume));

    MasterSlider->OnValueChanged.AddUniqueDynamic(this, &UOptionsMenu::OnMasterVolumeChanged);
    MusicSlider->OnValueChanged.AddUniqueDynamic(this, &UOptionsMenu::OnMusicVolumeChanged);
    SFXSlider->OnValueChanged.AddUniqueDynamic(this, &UOptionsMenu::OnSFXVolumeChanged);
    TextAnimate->OnClicked.AddUniqueDynamic(this, &UOptionsMenu::OnTextAnimateClicked);
    BackButton->OnClicked.AddUniqueDynamic(this, &UOptionsMenu::OnBackClicked);

    UpdateTextAnimateText();
}

void UOptionsMenu::InitializeMenu(UUserWidget* ParentMenuRef)
{
    ParentMenu = ParentMenuRef;
}

void UOptionsMenu::OnMasterVolumeChanged(float Value)
{
    if (!IsValid(VolumeMix) || !IsValid(MasterSoundClass))
        return;

    SS->SetMasterVolume(Value);

    UGameplayStatics::SetSoundMixClassOverride(this, VolumeMix, MasterSoundClass, Value, 1.0f, 0.1f, true);

    MasterVolumeText->SetText(FText::AsPercent(Value));
}

void UOptionsMenu::OnMusicVolumeChanged(float Value)
{
    if (!IsValid(VolumeMix) || !IsValid(MusicSoundClass))
        return;

    SS->SetMusicVolume(Value);

    UGameplayStatics::SetSoundMixClassOverride(this, VolumeMix, MusicSoundClass, Value, 1.0f, 0.1f, true);

    MusicVolumeText->SetText(FText::AsPercent(Value));
}

void UOptionsMenu::OnSFXVolumeChanged(float Value)
{
    if (!IsValid(VolumeMix) || !IsValid(SFXSoundClass))
        return;

    SS->SetSFXVolume(Value);
    
    UGameplayStatics::SetSoundMixClassOverride(this, VolumeMix, SFXSoundClass, Value, 1.0f, 0.1f, true);

    SFXVolumeText->SetText(FText::AsPercent(Value));
}

void UOptionsMenu::OnBackClicked()
{
    if(IsValid(SS))
        SS->SaveSettings();

    if (IsValid(ParentMenu))
        ParentMenu->SetVisibility(ESlateVisibility::Visible);

    RemoveFromParent();
}

void UOptionsMenu::OnTextAnimateClicked()
{
    if (!IsValid(SS))
        return;

    //Invert
    SS->SetTextAnimated(!SS->GetTextAnimated());

    UpdateTextAnimateText();
}

void UOptionsMenu::UpdateTextAnimateText()
{
    if (!IsValid(SS))
        return;

    bool Enabled = SS->GetTextAnimated();

    TextAnimateText->SetText(FText::FromString(Enabled ? TEXT("ON") : TEXT("OFF")));

    //Same color scheme as the rest red and green 

    //Get existing button style
    FButtonStyle ButtonStyle = TextAnimate->GetStyle();

    //Set normal color
    ButtonStyle.Normal.TintColor = FSlateColor(FLinearColor::FromSRGBColor(FColor::FromHex(Enabled ? TEXT("87C55F") : TEXT("FE88B1"))));

    //Set hovered color
    ButtonStyle.Hovered.TintColor = FSlateColor(FLinearColor::FromSRGBColor(FColor::FromHex(Enabled ? TEXT("A5D487") : TEXT("FEA6C4"))));

    //Set pressed color
    ButtonStyle.Pressed.TintColor = FSlateColor(FLinearColor::FromSRGBColor(FColor::FromHex(Enabled ? TEXT("79AC59") : TEXT("DC799D"))));

    TextAnimate->SetStyle(ButtonStyle);
}