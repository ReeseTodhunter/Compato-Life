// Fill out your copyright notice in the Description page of Project Settings.


#include "GeneratorMinigame.h"
#include "MinigameSubsystem.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"
#include "Kismet/GameplayStatics.h"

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
}

// Called when the game starts or when spawned
void AGeneratorMinigame::BeginPlay()
{
	Super::BeginPlay();
	
	CurrentTick = GeneratorTickSize;
	
	MinigameSubsystem = GetGameInstance()->GetSubsystem<UMinigameSubsystem>();

	PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PC->InputComponent))
	{
		EIC->BindAction(IA_LeftClick, ETriggerEvent::Completed, this, &AGeneratorMinigame::OnLeftClick);
	}
}

// Called every frame
void AGeneratorMinigame::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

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

void AGeneratorMinigame::OnLeftClick()
{
	UE_LOG(LogTemp, Warning, TEXT("LeftClicked"));

	FVector RayOrigin;
	FVector RayDirection;

	if (!PC->DeprojectMousePositionToWorld(RayOrigin, RayDirection))
	{
		UE_LOG(LogTemp, Warning, TEXT("GENERATORMINIGAME::Deprojection failed"));
		return;
	}

	FVector TraceEnd = RayOrigin + (RayDirection * 10000.0f);
	FHitResult Hit;

	if (GetWorld()->LineTraceSingleByChannel(Hit, RayOrigin, TraceEnd, ECC_Visibility))
	{
		AGeneratorMinigame* Generator = Cast<AGeneratorMinigame>(Hit.GetActor());

		if (Generator == this)
		{
			UE_LOG(LogTemp, Warning, TEXT("Hit"));
			CurrentTick += TickRate;
			CurrentTick = FMath::Clamp(CurrentTick, 0.0f, GeneratorTickSize);

			if (CurrentTick == GeneratorTickSize && MinigameSubsystem->GetIsAptMinigameActive())
				ResolveGame();
		}
	}
}

void AGeneratorMinigame::ResolveGame()
{
	MinigameSubsystem->SetIsAptMinigameActive(false);
	MinigameSubsystem->ResetActiveAptMinigame();
}