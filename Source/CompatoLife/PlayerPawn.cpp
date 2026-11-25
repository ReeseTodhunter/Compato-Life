// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerPawn.h"

#include "MinigameSubsystem.h"

#include "ShopWidget.h"
#include "ShopItemWidget.h"

#include "Block.h"
#include "Pato.h"
#include "GeneratorMinigame.h"
#include "BreakerMinigame.h"
#include "TrashMinigame.h"

#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Camera/CameraShakeBase.h"

// Sets default values
APlayerPawn::APlayerPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Setup the scene root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	//Setup the CameraSpringArm
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(Root);

	//Setup Camera
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(CameraBoom);

	//Setup Inventory
	Inventory = CreateDefaultSubobject<UInventory>(TEXT("Invenotry"));
}

// Called when the game starts or when spawned
void APlayerPawn::BeginPlay()
{
	Super::BeginPlay();
	
	MG = GetGameInstance()->GetSubsystem<UMinigameSubsystem>();
	PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	SetActorLocation(DefaultCameraLocation);
	UE_LOG(LogTemp, Warning, TEXT("IsBlockSelected: %s"), IsBlockSelected ? TEXT("true") : TEXT("false"));

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(this->InputComponent))
	{
		EIC->BindAction(IA_LeftClick, ETriggerEvent::Completed, this, &APlayerPawn::OnLeftClick);
		EIC->BindAction(IA_RightClick, ETriggerEvent::Started, this, &APlayerPawn::OnRightClickStarted);
		EIC->BindAction(IA_RightClick, ETriggerEvent::Completed, this, &APlayerPawn::OnRightClickCompleted);
		EIC->BindAction(IA_ScrollWheel, ETriggerEvent::Triggered, this, &APlayerPawn::OnScrollWheelTriggered);
		EIC->BindAction(IA_Movement, ETriggerEvent::Triggered, this, &APlayerPawn::OnMovementTriggered);
	}

	ShopWidget = CreateWidget<UShopWidget>(PC, ShopWidgetClass);
	ShopWidget->AddToViewport();
	ShopWidget->SetVisibility(ESlateVisibility::Hidden);
}

// Called every frame
void APlayerPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (IsDragging)
	{
		DragCamera();
		return;
	}

	if(!IsBlockSelected)
		OnHover();
}

// Called to bind functionality to input
void APlayerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void APlayerPawn::OnHover()
{
	AActor* HitActor = LineTraceActor();

	if (PrevActor == HitActor)
		return;

	if (IsValid(PrevActor))
	{
		if (ABlock* PrevBlock = Cast<ABlock>(PrevActor))
			PrevBlock->EndHover();
	
		if (APato* HitPato = Cast<APato>(PrevActor))
		{
			HitPato->EndHover();
		}
	}

	if (IsValid(HitActor))
	{
		if (ABlock* HitBlock = Cast<ABlock>(HitActor))
			HitBlock->StartHover(OverlayMaterial);

		if (APato* HitPato = Cast<APato>(HitActor))
		{
			HitPato->StartHover();
		}
	}

	PrevActor = HitActor;
}

void APlayerPawn::OnLeftClick()
{
	AActor* HitActor = LineTraceActor();

	if (!IsValid(HitActor))
		return;

	if(HitActor->IsA(ShopActorClass))
		OpenShop(HitActor);

	if (HitActor->IsA(BlockClass))
		LeftClickBlock(Cast<ABlock>(HitActor));
}

void APlayerPawn::OnRightClickStarted()
{
	if(!MG->GetIsMinigameZoomedIn())
		IsDragging = true;
}

void APlayerPawn::OnRightClickCompleted()
{
	IsDragging = false;
}

void APlayerPawn::OnScrollWheelTriggered(const FInputActionValue& Value)
{
	if (IsBuildMode || MG->GetIsMinigameZoomedIn())
		return;

	float Input = Value.Get<float>();

	FVector CurrentLocation = GetActorLocation();
	FVector NewLocation = CurrentLocation;

	NewLocation.Y += Input * 100.0f;
	NewLocation.Y = FMath::Clamp(NewLocation.Y, -1200.0f, -115.0f);

	SetActorLocation(NewLocation);

	float NewMovementSpeed = NewLocation.Y / -1200.0f;

	MovementSpeed = 1 / NewMovementSpeed * 15.0f;

	MovementSpeed =	FMath::Clamp(MovementSpeed, MinMaxMovementSpeed.X, MinMaxMovementSpeed.Y);

	float NewPanSpeed = NewMovementSpeed * 30.0f;

	NewPanSpeed = FMath::Clamp(NewPanSpeed, MinMaxPanSpeed.X, MinMaxPanSpeed.Y);

	PanSpeed = NewPanSpeed;
}

void APlayerPawn::OnMovementTriggered(const FInputActionValue& Value)
{
	if (IsBuildMode || MG->GetIsMinigameZoomedIn())
		return;

	FVector2D Input = Value.Get<FVector2D>();

	FVector CurrentLocation = GetActorLocation();
	FVector NewLocation = CurrentLocation;

	NewLocation.Z += Input.Y * MovementSpeed;
	NewLocation.Z = FMath::Clamp(NewLocation.Z, 100.0f, 800.0f);

	NewLocation.X += Input.X * MovementSpeed;
	NewLocation.X = FMath::Clamp(NewLocation.X, -1500.0f, 1500.0f);

	SetActorLocation(NewLocation);
}

void APlayerPawn::DragCamera()
{
	float DeltaX;
	float DeltaY;

	PC->GetInputMouseDelta(DeltaX, DeltaY);

	DeltaX *= PanSpeed;
	DeltaY *= -PanSpeed;

	FVector CurrentLocation = GetActorLocation();
	FVector NewLocation = CurrentLocation;

	NewLocation.X += DeltaX;
	NewLocation.X = FMath::Clamp(NewLocation.X, -1500.0f, 1500.0f);

	NewLocation.Z += DeltaY;
	NewLocation.Z = FMath::Clamp(NewLocation.Z, 100.0f, 800.0f);

	SetActorLocation(NewLocation);
}

void APlayerPawn::ToggleSelectedBlock(FVector WorldPos, bool SwitchSeleted, FVector DefaultOffset)
{
	FVector NewLocation = WorldPos;

	if (!SwitchSeleted) // Not called when switching thru pato sidebar from one pato block to another thats why we wont need to update old worldpos
	{
		if (IsBlockSelected) // Is block is already selected go back to old world pos
		{
			SetActorLocation(OldWorldPos);
			IsBlockSelected = false;

			return;
		}

		// Sets Oldworldpos

		OldWorldPos = GetActorLocation();
	}

	// Bunch of offsets for camera pos
	NewLocation.Y -= 115.0f;
	NewLocation.Z += 100.0f;

	NewLocation += DefaultOffset;

	UE_LOG(LogTemp, Warning, TEXT("New Location: %s"), *NewLocation.ToString());

	SetActorLocation(NewLocation);

	IsBlockSelected = true;

	PanSpeed = MinMaxPanSpeed.X;
	MovementSpeed = MinMaxMovementSpeed.X;
}

void APlayerPawn::OpenShop(AActor* ShopActor)
{
	ToggleSelectedBlock(ShopActor->GetActorLocation(), IsBlockSelected, FVector(0.0f,0.0f, -50.0f));
	ShopWidget->SetVisibility(ESlateVisibility::Visible);
	ShopWidget->SetIsShopOpen(true);
}

void APlayerPawn::LeftClickBlock(ABlock* Block)
{
	if (!IsValid(Block))
		return;

	if (!Block->GetIsOwned())
		return;
	
	// Add check here that player isnt in BuildMode

	if (MG->GetIsMinigameZoomedIn())
		return;

	if (!Block->GetBlockStatusActive())
		return;

	if ((MG->GetIsAptMinigameActive()) && (MG->GetActiveAptMinigame() == EAptMinigameType::Generator))
	{
		AGeneratorMinigame* Generator = Cast<AGeneratorMinigame>(UGameplayStatics::GetActorOfClass(GetWorld(), AGeneratorMinigame::StaticClass()));
		Block->MinigameZoom(Generator->GetActorLocation());
		return;
	}

	if (Block->GetBreaker()->GetIsMinigameActive())
	{
		Block->SetActiveMinigame(EMinigameType::BlockBreaker);
		Block->MinigameZoom(Block->GetBreakerBoardMesh()->GetComponentLocation());
		return;
	}
	else if (Block->GetTrash()->GetIsMinigameActive())
	{
		Block->SetActiveMinigame(EMinigameType::BlockTrash);
		Block->MinigameZoom(Block->GetBlockMesh()->GetComponentLocation());
		return;
	}

	if (!Block->StartRandomMinigame())
		Block->ToggleBlockStatus();

}

AActor* APlayerPawn::LineTraceActor()
{
	FVector RayOrigin;
	FVector RayDirection;

	if (!PC->DeprojectMousePositionToWorld(RayOrigin, RayDirection))
		return nullptr;

	FVector TraceEnd = RayOrigin + (RayDirection * 10000.0f);
	FHitResult Hit;

	GetWorld()->LineTraceSingleByChannel(Hit, RayOrigin, TraceEnd, ECC_Visibility);

	return Hit.GetActor();
}

void APlayerPawn::PlayCameraShake(float Scale)
{
	if (!IsValid(PC)) 
		return;
	if (!IsValid(CameraShakeClass)) 
		return;

	PC->ClientStartCameraShake(CameraShakeClass, Scale);
}