// Fill out your copyright notice in the Description page of Project Settings.


#include "MinigameSubsystem.h"

void UMinigameSubsystem::SetIsMinigameZoomedIn(bool Status)
{
	IsMinigameZoomedIn = Status;
}

void UMinigameSubsystem::SetIsAptMinigameActive(bool Status)
{
	IsAptMinigameActive = Status;
}

void UMinigameSubsystem::StartGroupMinigame(EAptMinigameType MinigameType)
{
	IsAptMinigameActive = true;

	ActiveAptMinigame = MinigameType;
}

void UMinigameSubsystem::ResetActiveAptMinigame()
{
	ActiveAptMinigame = EAptMinigameType::None;
}