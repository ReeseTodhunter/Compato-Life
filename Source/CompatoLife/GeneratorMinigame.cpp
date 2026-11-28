// Fill out your copyright notice in the Description page of Project Settings.


#include "GeneratorMinigame.h"
#include "GeneratorButton.h"

#include "MinigameSubsystem.h"

#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

// Sets default values
AGeneratorMinigame::AGeneratorMinigame()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Setup the scene root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	//Setup the Genrator's Mesh component
	GeneratorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GeneratorMesh"));
	GeneratorMesh->SetupAttachment(Root);

	//Setup the Genrator's Mesh component
	GaugeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GaugeMesh"));
	GaugeMesh->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void AGeneratorMinigame::BeginPlay()
{
	Super::BeginPlay();
	
	CurrentTick = GeneratorTickSize;
	
	MinigameSubsystem = GetGameInstance()->GetSubsystem<UMinigameSubsystem>();

	FVector WorldSpawnLocation = GetActorTransform().TransformPosition(ButtonSpawnLocation);
	FTransform SpawnTransform(FRotator::ZeroRotator, WorldSpawnLocation, FVector(1.0f, 1.0f, 1.0f));

	GeneratorButton = GetWorld()->SpawnActor<AGeneratorButton>(GeneratorButtonClass, SpawnTransform);
	GeneratorButton->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform);

	CurrentRotation = DefaultGaugeRotation.Y;

	GaugeMesh->SetRelativeRotation(FRotator(CurrentRotation, 180.0f, 0.0f));
}

// Called every frame
void AGeneratorMinigame::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	float GaugeRotationAlpha = CurrentTick / GeneratorTickSize;
	float TargetRotation = FMath::Lerp(MaxGaugeRotation.Y, DefaultGaugeRotation.Y, GaugeRotationAlpha);

	CurrentRotation = FMath::FInterpTo(CurrentRotation, TargetRotation, DeltaTime, 4.5f);
	GaugeMesh->SetRelativeRotation(FRotator(CurrentRotation, 180.0f, 0.0f));

	if (MinigameSubsystem->GetIsAptMinigameActive())
		return;

	if (CurrentTick < 0)
	{
		MinigameSubsystem->StartGroupMinigame(EAptMinigameType::Generator);
	}
	else
	{
		CurrentTick -= DeltaTime;
	}

}

void AGeneratorMinigame::OnLeftClickGeneratorButton()
{
	if (!GeneratorButton->PressedButton())
		return;

	CurrentTick += TickRate;
	CurrentTick = FMath::Clamp(CurrentTick, 0.0f, GeneratorTickSize);

	if (CurrentTick == GeneratorTickSize && MinigameSubsystem->GetIsAptMinigameActive())
		ResolveGame();
}

void AGeneratorMinigame::ResolveGame()
{
	MinigameSubsystem->SetIsAptMinigameActive(false);
	MinigameSubsystem->ResetActiveAptMinigame();
}