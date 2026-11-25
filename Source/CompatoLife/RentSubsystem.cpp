// Fill out your copyright notice in the Description page of Project Settings.


#include "RentSubsystem.h"

#include "LevelManager.h"

void URentSubsystem::Initiate()
{
	LM = GetGameInstance()->GetSubsystem<ULevelManager>();
}

void URentSubsystem::AddBlock(ABlock* Block)
{
	ActiveBlock.AddUnique(Block);
}

void URentSubsystem::RemoveBlock(ABlock* Block)
{
	ActiveBlock.Remove(Block);
}

void URentSubsystem::CollectRent()
{
	for (int32 i = 0; i < ActiveBlock.Num() - 1; ++i)
	{
		LM->AddCash(200);
	}
}