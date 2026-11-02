// Fill out your copyright notice in the Description page of Project Settings.


#include "EggLootBox.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"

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

	PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EIC->BindAction(IA_LeftClick, ETriggerEvent::Started, this, &AEggLootBox::OnLeftClickStarted);
	}	
}

void AEggLootBox::OnLeftClickStarted()
{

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

