// Fill out your copyright notice in the Description page of Project Settings.


#include "BreakerMinigame.h"

#include "Pato.h"
#include "Block.h"
#include "PlayerPawn.h"

#include "MinigameSubsystem.h"

#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "NiagaraComponent.h"

// Sets default values for this component's properties
UBreakerMinigame::UBreakerMinigame()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UBreakerMinigame::BeginPlay()
{
	Super::BeginPlay();
	
	ParentBlock = Cast<ABlock>(GetOwner());
	IA_LeftClick = ParentBlock->GetIA_LeftClick();

	PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PC->InputComponent))
	{
		EIC->BindAction(IA_LeftClick, ETriggerEvent::Completed, this, &UBreakerMinigame::OnLeftClick);
	}
}

void UBreakerMinigame::OnLeftClick()
{
	if (!IsMinigameActive || !IsValid(PC) || !GetWorld()->GetGameInstance()->GetSubsystem<UMinigameSubsystem>()->GetIsMinigameZoomedIn())
		return;

	if (!IsMinigameInitialized)
		return;

	FVector RayOrigin;
	FVector RayDirection;

	if (!PC->DeprojectMousePositionToWorld(RayOrigin, RayDirection))
	{
		UE_LOG(LogTemp, Warning, TEXT("BREAKERMINIGAME::Deprojection failed"));
		return;
	}

	FVector TraceEnd = RayOrigin + (RayDirection * 10000.0f);

	FHitResult Hit;

	if (GetWorld()->LineTraceSingleByChannel(Hit, RayOrigin, TraceEnd, ECC_Visibility))
	{
		UStaticMeshComponent* HitSwitch = Cast<UStaticMeshComponent>(Hit.GetComponent()->GetAttachParent());

		if (!BreakerSwitchMesh.Contains(HitSwitch))
			return;

		SwitchFlip(HitSwitch);
	}
	else
	{
		return;
	}
}

// Called every frame
void UBreakerMinigame::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UBreakerMinigame::InitializeBreakerMinigame(UStaticMeshComponent* BoardMesh, const TArray<UStaticMeshComponent*>& SwitchMeshes)
{
	BreakerBoardMesh = BoardMesh;
	BreakerSwitchMesh = SwitchMeshes;

	BreakerState.Empty();

	for (UStaticMeshComponent* Switch : BreakerSwitchMesh)
		if (IsValid(Switch))
			BreakerState.Add(Switch, false);
}

bool UBreakerMinigame::StartGame(APato* Pato)
{
	if (!IsValid(Pato)) return false;

	IsMinigameActive = true;

	EPatoState State = Pato->GetPatoState();

	if (State == EPatoState::MINIGAME)
	{
		for (const auto& BreakerSwitch : BreakerSwitchMesh)
		{
			if (!IsValid(BreakerSwitch))
				continue;

			bool flip = FMath::FRandRange(0.0f, 1.0f) < 0.75f;

			if (flip)
				BreakerState[BreakerSwitch] = true;
		}

		TArray<TObjectPtr<UStaticMeshComponent>> tempBreakerSwitches;

		for (const auto& BreakerSwitch : BreakerSwitchMesh)
		{
			if (!IsValid(BreakerSwitch))
				continue;

			if (BreakerState.FindRef(BreakerSwitch))
				tempBreakerSwitches.AddUnique(BreakerSwitch);
		}

		int32 i = 0;

		BreakerSequence.Empty();

		while (!tempBreakerSwitches.IsEmpty())
		{
			int32 RandomIndex = FMath::RandRange(0, tempBreakerSwitches.Num() - 1);

			BreakerSequence.Add(tempBreakerSwitches[RandomIndex]);
			tempBreakerSwitches.RemoveAt(RandomIndex);
		}

		if (SetupInitialFlips())
		{
			return true;
		}
		else
		{
			IsMinigameActive = false;
			return false;
		}
	}
	else
	{
		IsMinigameActive = false;
		return false;
	}
}

//Start initial flips
bool UBreakerMinigame::SetupInitialFlips()
{
	CurrentSwitchIndex = 0;

	if (BreakerSequence.IsEmpty()) return false;

	GetWorld()->GetTimerManager().SetTimer(FlipTimer, this, &UBreakerMinigame::FlipNextSwitch, 0.5f, true);

	return true;
}

void UBreakerMinigame::FlipNextSwitch()
{
	if (CurrentSwitchIndex >= BreakerSequence.Num())
	{
		CurrentSwitchIndex = 0;
		GetWorld()->GetTimerManager().ClearTimer(FlipTimer);
		IsMinigameInitialized = true;
		return;
	}

	UStaticMeshComponent* BreakerSwitch = BreakerSequence[CurrentSwitchIndex];

	if (IsValid(BreakerSwitch))
	{
		FVector Location = BreakerSwitch->GetRelativeLocation();
		BreakerSwitch->SetRelativeLocation(FVector(Location.X, Location.Y, OffSwitchPos));
	}

	++CurrentSwitchIndex;
}

void UBreakerMinigame::SwitchFlip(TObjectPtr<UStaticMeshComponent> HitBreakerSwitch)
{
	if (IsValid(HitBreakerSwitch))
	{
		FVector Location = HitBreakerSwitch->GetRelativeLocation();

		if(FMath::IsNearlyEqual(Location.Z, OffSwitchPos))
			HitBreakerSwitch->SetRelativeLocation(FVector(Location.X, Location.Y, OnSwitchPos)); // 0.46 is ON
		else
			HitBreakerSwitch->SetRelativeLocation(FVector(Location.X, Location.Y, OffSwitchPos)); // 1.5 is OFF
	}

	GetWorld()->GetTimerManager().SetTimer(FlipTimer, [this, HitBreakerSwitch]() { CheckFlipValidity(HitBreakerSwitch);	}, 0.1f, false);
}

void UBreakerMinigame::CheckFlipValidity(TObjectPtr<UStaticMeshComponent> HitBreakerSwitch)
{
	if (!IsValid(PC))
		return;

	if (BreakerSequence[CurrentSwitchIndex] == HitBreakerSwitch)
	{
		if (CurrentSwitchIndex == BreakerSequence.Num() - 1)
		{
			CurrentSwitchIndex = 0;
			ResolveGame();

			return;
		}

		++CurrentSwitchIndex;

		return;
	}

	FVector Location = HitBreakerSwitch->GetRelativeLocation();

	SpawnSparks(HitBreakerSwitch->GetComponentLocation());
	if (APlayerPawn* Player = Cast<APlayerPawn>(PC->GetPawn()))
		Player->PlayCameraShake(CameraShakeIntensity);

	if (BreakerSequence.Find(HitBreakerSwitch) != INDEX_NONE && BreakerSequence.Find(HitBreakerSwitch) > CurrentSwitchIndex)
		HitBreakerSwitch->SetRelativeLocation(FVector(Location.X, Location.Y, OffSwitchPos));
	else
		HitBreakerSwitch->SetRelativeLocation(FVector(Location.X, Location.Y, OnSwitchPos));
}

void UBreakerMinigame::ResolveGame()
{
    IsMinigameActive = false;
    IsMinigameInitialized = false;

    if (ParentBlock)
        ParentBlock->ExitMinigame();
}

void UBreakerMinigame::SpawnSparks(FVector SpawnLocation)
{
	if (!IsValid(SparksEffect))
		return;

	UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), SparksEffect, SpawnLocation, FRotator::ZeroRotator, FVector(1.0f), true, true, ENCPoolMethod::None, true);
}