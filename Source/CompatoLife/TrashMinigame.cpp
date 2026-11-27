// Fill out your copyright notice in the Description page of Project Settings.


#include "TrashMinigame.h"

#include "Pato.h"
#include "Block.h"

//#include "TrashItem.h"
#include "MinigameSubsystem.h"

#include "Engine/StaticMesh.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"


// Sets default values for this component's properties
UTrashMinigame::UTrashMinigame()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UTrashMinigame::BeginPlay()
{
	Super::BeginPlay();

	ParentBlock = Cast<ABlock>(GetOwner());
	IA_LeftClick = ParentBlock->GetIA_LeftClick();

	PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PC->InputComponent))
	{
		EIC->BindAction(IA_LeftClick, ETriggerEvent::Completed, this, &UTrashMinigame::OnLeftClick);
	}	
}


// Called every frame
void UTrashMinigame::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	
}

void UTrashMinigame::OnLeftClick()
{
	if (!IsMinigameActive || !IsValid(PC) || !GetWorld()->GetGameInstance()->GetSubsystem<UMinigameSubsystem>()->GetIsMinigameZoomedIn())
		return;

	FVector RayOrigin;
	FVector RayDirection;

	if (!PC->DeprojectMousePositionToWorld(RayOrigin, RayDirection))
	{
		UE_LOG(LogTemp, Warning, TEXT("TRASHMINIGAME::Deprojection failed"));
		return;
	}

	FVector TraceEnd = RayOrigin + (RayDirection * 10000.0f);

	FHitResult Hit;

	if (GetWorld()->LineTraceSingleByChannel(Hit, RayOrigin, TraceEnd, ECC_Visibility))
	{
		UStaticMeshComponent* HitTrash = Cast<UStaticMeshComponent>(Hit.GetComponent());
		
		if (!IsValid(HitTrash))
			return;

		if (SpawnedMeshes.Contains(HitTrash))
		{
			SpawnedMeshes.Remove(HitTrash);
			HitTrash->DestroyComponent();
		}

		if (SpawnedMeshes.IsEmpty())
			ResolveGame();
	}
	else
	{
		return;
	}
}

bool UTrashMinigame::StartGame(APato* Pato)
{
	if (!IsValid(Pato)) return false;

	IsMinigameActive = true;

	EPatoState State = Pato->GetPatoState();

	if (State == EPatoState::MINIGAME)
	{
		int32 TrashQuantity = FMath::RandRange(3, 6);

		for (int32 i = 0; i < TrashQuantity; i++)
		{
			FVector RandomLocation = ParentBlock->GetRandomPositionInBlock();

			/*ATrashItem* SpawnedTrash = GetWorld()->SpawnActor<ATrashItem>(TrashItemClass, RandomLocation);*/

			UStaticMeshComponent* SpawnedMesh =	NewObject<UStaticMeshComponent>(ParentBlock);

			SpawnedMesh->SetStaticMesh(TrashMeshes[FMath::RandRange(0, TrashMeshes.Num() - 1)]);
			SpawnedMesh->SetupAttachment(ParentBlock->GetRootComponent());
			SpawnedMesh->RegisterComponent();

			SpawnedMesh->SetRelativeLocation(FVector(RandomLocation.X, RandomLocation.Y, ZOffset));

			SpawnedMesh->SetRelativeScale3D(FVector(0.1f, 0.1f, 0.1f));

			/*SpawnedMesh->SetSimulatePhysics(true);
			SpawnedMesh->SetEnableGravity(true);*/
			SpawnedMeshes.Add(SpawnedMesh);
		}

		if (!SpawnedMeshes.IsEmpty())
			return true;
		else
			return false;
	}
	else
	{
		IsMinigameActive = false;
		return false;
	}
}

void UTrashMinigame::ResolveGame()
{
	IsMinigameActive = false;

	if (ParentBlock)
		ParentBlock->ExitMinigame();
}