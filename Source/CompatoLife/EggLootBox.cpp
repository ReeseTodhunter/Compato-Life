// Fill out your copyright notice in the Description page of Project Settings.


#include "EggLootBox.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"
#include "LevelManager.h"
#include "Inventory.h"
#include "NotificationInterface.h"

// Sets default values
AEggLootBox::AEggLootBox()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Setup the scene root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	//Setup the Pato's Mesh component
	EggMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EggMesh"));
	EggMesh->SetupAttachment(Root);
	EggMesh->SetSimulatePhysics(true);
	EggMesh->SetEnableGravity(true);
}

// Called when the game starts or when spawned
void AEggLootBox::BeginPlay()
{
	Super::BeginPlay();

	BreakClicks = FMath::RandRange(2, 4);

	PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EIC->BindAction(IA_LeftClick, ETriggerEvent::Started, this, &AEggLootBox::OnLeftClickStarted);
	}

	TArray<AActor*> Managers;
	UGameplayStatics::GetAllActorsWithInterface(this, UNotificationInterface::StaticClass(), Managers);

	if (Managers.Num() > 0)
		INotificationInterface::Execute_AddNotification(Managers[0], FText::FromString(TEXT("You have received an egg!!")));

}

void AEggLootBox::OnLeftClickStarted()
{
	FVector WorldLocation;
	FVector WorldDirection;

	if (PC->DeprojectMousePositionToWorld(WorldLocation, WorldDirection))
	{
		FVector End = WorldLocation + (WorldDirection * 10000.0f);

		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(PC->GetPawn());

		if (GetWorld()->LineTraceSingleByChannel(Hit, WorldLocation, End, ECC_Visibility, Params))
		{
			if (!(Hit.GetActor() == this))
			{
				return;
			}
		}
	}

	++ClicksPerformed;

	if (ClicksPerformed < BreakClicks)
		return;

	ULevelManager* LM = GetGameInstance()->GetSubsystem<ULevelManager>();

	if (!IsValid(LM) || !IsValid(LM->InventoryRef) || !IsValid(DroppedItem))
		return;

	const int32 ItemIndex = LM->CurrentLootPool.Find(DroppedItem);

	if (ItemIndex != INDEX_NONE)
	{
		LM->CurrentLootPool.RemoveAt(ItemIndex);
		LM->InventoryRef->AddToInventory(DroppedItem);
	}

	Destroy();
}

// Called every frame
void AEggLootBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AEggLootBox::InitializeEgg(UItemDefinition* ItemDefinition)
{
	DroppedItem = ItemDefinition;
}

