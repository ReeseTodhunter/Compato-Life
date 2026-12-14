// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerPawn.h"

#include "MinigameSubsystem.h"
#include "LevelManager.h"
#include "SettingsSubsystem.h"

#include "ShopWidget.h"
#include "ShopItemWidget.h"
#include "PauseMenu.h"
#include "InventoryPanel.h"
#include "BaseRentWidget.h"

#include "Block.h"
#include "Furniture.h"
#include "Pato.h"
#include "GeneratorMinigame.h"
#include "GeneratorButton.h"
#include "BreakerMinigame.h"
#include "TrashMinigame.h"
#include "Rent.h"

#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Blueprint/UserWidget.h"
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
	
	//Initialize audio settings
	if (USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>())
		Settings->InitializeAudio(VolumeMix, MasterSoundClass, MusicSoundClass, SFXSoundClass);

	MG = GetGameInstance()->GetSubsystem<UMinigameSubsystem>();
	PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	SetActorLocation(DefaultCameraLocation);

	OldPos = GetActorLocation();

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(this->InputComponent))
	{
		EIC->BindAction(IA_LeftClick, ETriggerEvent::Started, this, &APlayerPawn::OnLeftClick);
		EIC->BindAction(IA_RightClick, ETriggerEvent::Started, this, &APlayerPawn::OnRightClickStarted);
		EIC->BindAction(IA_RightClick, ETriggerEvent::Completed, this, &APlayerPawn::OnRightClickCompleted);
		EIC->BindAction(IA_ScrollWheel, ETriggerEvent::Triggered, this, &APlayerPawn::OnScrollWheelTriggered);
		EIC->BindAction(IA_Movement, ETriggerEvent::Triggered, this, &APlayerPawn::OnMovementTriggered);
		EIC->BindAction(IA_Pause, ETriggerEvent::Started, this, &APlayerPawn::OpenPauseMenu);
	}

	ShopWidget = CreateWidget<UShopWidget>(PC, ShopWidgetClass);
	ShopWidget->AddToViewport();
	ShopWidget->SetVisibility(ESlateVisibility::Hidden);

	BaseRentWidget = CreateWidget<UBaseRentWidget>(PC, BaseRentWidgetClass);
	BaseRentWidget->AddToViewport();
	BaseRentWidget->SetVisibility(ESlateVisibility::Hidden);

	if (!IsValid(InventoryPanelRef))
	{
		TArray<UUserWidget*> FoundWidgets;

		UWidgetBlueprintLibrary::GetAllWidgetsOfClass(GetWorld(), FoundWidgets, UInventoryPanel::StaticClass(), false);

		if (FoundWidgets.Num() > 0)
			InventoryPanelRef = Cast<UInventoryPanel>(FoundWidgets[0]);
	}

	ULevelManager* LM = GetGameInstance()->GetSubsystem<ULevelManager>();

	if (LM->IsGameplayStarted)
		return;

	//Disable Input
	FInputModeUIOnly InputMode;

	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = true;

	PlayerPawnState = EPlayerState::LOCKED;
}

// Called every frame
void APlayerPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (!IsBlockSelected)
		OnHover();

	if (IsDragging)
	{
		DragCamera();
		return;
	}

	if (IsBlockSelected)
	{
		if (ABlock* PrevBlock = Cast<ABlock>(PrevActor))
		{
			PrevBlock->EndHover();

			if (IsValid(PrevBlock->GetPato()))
			{
				if (PrevBlock->GetPato()->GetPatoState() == EPatoState::SELECTED)
				{
					if (IsValid(BaseRentWidget))
						BaseRentWidget->SetVisibility(ESlateVisibility::Hidden);
				}
			}
		}
	}

	if(MG->GetIsMinigameZoomedIn())
	{
		if (IsBlockSelected)
			EndBlockSelected();
	}
}

// Called to bind functionality to input
void APlayerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void APlayerPawn::OnHover()
{
	if (PlayerPawnState == EPlayerState::LOCKED)
		return;

	AActor* HitActor = LineTraceActor();

	FVector CurrentLocation = GetActorLocation();

	if (OldPos.Y != CurrentLocation.Y)
	{
		float ZoomLevel = (CurrentLocation.Y / -1700.0f) * 10.0f;
		ZoomLevel = FMath::Clamp(ZoomLevel, 1.0f, 10.0f);

		if (IsValid(CurrentHoverMaterial))
			CurrentHoverMaterial->SetScalarParameterValue(FName("OffSet"), ZoomLevel);

		if (ABlock* HitBlock = Cast<ABlock>(HitActor))
			HitBlock->StartHover(CurrentHoverMaterial);
	}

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
		{
			if (HitBlock->GetCurrentBlockStatus() == EBlockStatus::None)
			{
				if (IsValid(RedOverlayMaterial))
				{
					CurrentHoverMaterial = UMaterialInstanceDynamic::Create(RedOverlayMaterial, this);

					if (IsValid(CurrentHoverMaterial))
					{
						float ZoomLevel = (CurrentLocation.Y / -1700.0f) * 10.0f;
						ZoomLevel = FMath::Clamp(ZoomLevel, 1.0f, 10.0f);

						CurrentHoverMaterial->SetScalarParameterValue(FName("OffSet"), ZoomLevel);
						HitBlock->StartHover(CurrentHoverMaterial);
					}
				}
			}
			else
			{
				if (IsValid(GreenOverlayMaterial))
				{
					CurrentHoverMaterial = UMaterialInstanceDynamic::Create(GreenOverlayMaterial, this);

					if (IsValid(CurrentHoverMaterial))
					{
						float ZoomLevel = (CurrentLocation.Y / -1700.0f) * 10.0f;
						ZoomLevel = FMath::Clamp(ZoomLevel, 1.0f, 10.0f);

						CurrentHoverMaterial->SetScalarParameterValue(FName("OffSet"), ZoomLevel);
						HitBlock->StartHover(CurrentHoverMaterial);
					}
				}
			}
		}

		if (APato* HitPato = Cast<APato>(HitActor))
		{
			HitPato->StartHover();
		}
	}

	PrevActor = HitActor;
}

void APlayerPawn::OnLeftClick()
{
	if (PlayerPawnState == EPlayerState::LOCKED)
		return;

	AActor* HitActor = LineTraceActor();

	if (!IsValid(HitActor))
		return;

	if (HitActor->IsA(ShopActorClass))
		OpenShop(HitActor);

	if (HitActor->IsA(BlockClass))
		Cast<ABlock>(HitActor)->OnLeftClick();

	if (HitActor->IsA(FurnitureClass))
	{
		AFurniture* Furniture = Cast<AFurniture>(HitActor);

		if (IsValid(Furniture))
		{
			Furniture->GetHomeBlock()->OnLeftClick();
		}
	}

	if (APato* HitPato = Cast<APato>(HitActor))
		if (IsValid(HitPato->GetHomeBlock()))
			HitPato->GetHomeBlock()->OnLeftClick();

	if (HitActor->IsA(GeneratorButtonClass))
	{
		AGeneratorButton* Button = Cast<AGeneratorButton>(HitActor);
		AGeneratorMinigame* Generator = Cast<AGeneratorMinigame>(Button->GetAttachParentActor());
		
		Generator->OnLeftClickGeneratorButton();
	}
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
	if (PlayerPawnState == EPlayerState::LOCKED || IsBuildMode || MG->GetIsMinigameZoomedIn())
		return;

	float Input = Value.Get<float>();

	FVector CurrentLocation = GetActorLocation();
	FVector NewLocation = CurrentLocation;

	NewLocation.Y += Input * 100.0f;
	NewLocation.Y = FMath::Clamp(NewLocation.Y, -1700.0f, -115.0f);

	SetActorLocation(NewLocation);

	float NewMovementSpeed = NewLocation.Y / -1200.0f;

	MovementSpeed = 1 / NewMovementSpeed * 15.0f;

	MovementSpeed =	FMath::Clamp(MovementSpeed, MinMaxMovementSpeed.X, MinMaxMovementSpeed.Y);

	float NewPanSpeed = NewMovementSpeed * 30.0f;

	NewPanSpeed = FMath::Clamp(NewPanSpeed, MinMaxPanSpeed.X, MinMaxPanSpeed.Y);

	PanSpeed = NewPanSpeed;

	if (IsBlockSelected)
		EndBlockSelected();
}

void APlayerPawn::OnMovementTriggered(const FInputActionValue& Value)
{
	if (PlayerPawnState == EPlayerState::LOCKED ||IsBuildMode || MG->GetIsMinigameZoomedIn())
		return;

	FVector2D Input = Value.Get<FVector2D>();

	FVector CurrentLocation = GetActorLocation();
	FVector NewLocation = CurrentLocation;

	NewLocation.Z += Input.Y * MovementSpeed;
	NewLocation.Z = FMath::Clamp(NewLocation.Z, 100.0f, 1000.0f);

	NewLocation.X += Input.X * MovementSpeed;
	NewLocation.X = FMath::Clamp(NewLocation.X, -1600.0f, 1600.0f);

	SetActorLocation(NewLocation);

	if (IsBlockSelected)
		EndBlockSelected();
}

void APlayerPawn::DragCamera()
{
	if (PlayerPawnState == EPlayerState::LOCKED)
		return;

	float DeltaX;
	float DeltaY;

	PC->GetInputMouseDelta(DeltaX, DeltaY);

	DeltaX *= PanSpeed;
	DeltaY *= -PanSpeed;

	FVector CurrentLocation = GetActorLocation();
	FVector NewLocation = CurrentLocation;

	NewLocation.Z += DeltaY;
	NewLocation.Z = FMath::Clamp(NewLocation.Z, 100.0f, 1000.0f);

	NewLocation.X += DeltaX;
	NewLocation.X = FMath::Clamp(NewLocation.X, -1600.0f, 1600.0f); //,

	SetActorLocation(NewLocation);

	if (IsBlockSelected)
		EndBlockSelected();
}

void APlayerPawn::ToggleSelectedBlock(FVector WorldPos, bool SwitchSeleted, FVector DefaultOffset, ABlock* Block)
{
	//UE_LOG(LogTemp, Error, TEXT("IsBlockSelected: %s"), IsBlockSelected ? TEXT("true") : TEXT("false"));

	if (!IsValid(InventoryPanelRef))
	{
		TArray<UUserWidget*> FoundWidgets;

		UWidgetBlueprintLibrary::GetAllWidgetsOfClass(GetWorld(), FoundWidgets, UInventoryPanel::StaticClass(), false);

		if (FoundWidgets.Num() > 0)
			InventoryPanelRef = Cast<UInventoryPanel>(FoundWidgets[0]);
	}

	FVector NewLocation = WorldPos;

	if (!SwitchSeleted) // Not called when switching thru pato sidebar from one pato block to another thats why we wont need to update old worldpos
	{
		if (IsBlockSelected) // Is block is already selected go back to old world pos
		{
			SetActorLocation(OldWorldPos);
	
			EndBlockSelected();

			return;
		}

		// Sets Oldworldpos

		OldWorldPos = GetActorLocation();
	}

	// Bunch of offsets for camera pos
	NewLocation.Y -= 115.0f;
	NewLocation.Z += 100.0f;

	NewLocation += DefaultOffset;

	SetActorLocation(NewLocation);

	IsBlockSelected = true;
	SelectedBlock = Block;

	if (IsValid(BaseRentWidget) && IsValid(Block))
	{
		BaseRentWidget->SetVisibility(ESlateVisibility::Visible);
		UpdateBaseRentWidget(Block);
	}

	if (IsValid(InventoryPanelRef))
		InventoryPanelRef->OnFurnitureTabButtonClicked();

	PanSpeed = MinMaxPanSpeed.X;
	MovementSpeed = MinMaxMovementSpeed.X;
}

void APlayerPawn::EndBlockSelected()
{
	SelectedBlock = nullptr;

	IsBlockSelected = false;

	if (IsValid(BaseRentWidget))
		BaseRentWidget->SetVisibility(ESlateVisibility::Hidden);

	if (IsValid(InventoryPanelRef))
		if(IsPatoSelected)
			InventoryPanelRef->OnFoodTabButtonClicked();
		else
			InventoryPanelRef->ToggleInventory(false);
}

void APlayerPawn::UpdateBaseRentWidget(ABlock* Block)
{
	if (!IsValid(BaseRentWidget) || !IsValid(Block))
		return;

	if (SelectedBlock != Block || !IsBlockSelected)
		return;

	if (!IsValid(Block->GetPato()))
		return;

	if (BaseRentWidget->GetVisibility() != ESlateVisibility::Visible)
		return;

	BaseRentWidget->UpdateText(FText::AsNumber(FMath::RoundToInt(Block->GetRentComponent()->GetCurrentRent(true))));
}

void APlayerPawn::SetIsBlockSelected(bool Selected)
{
	if (!Selected)
	{
			EndBlockSelected();
	}

	IsBlockSelected = Selected;
}

void APlayerPawn::OpenShop(AActor* ShopActor)
{
	ToggleSelectedBlock(ShopActor->GetActorLocation(), IsBlockSelected, FVector(0.0f,0.0f, -50.0f));
	ShopWidget->SetVisibility(ESlateVisibility::Visible);
	ShopWidget->OnFoodTabButtonClicked();
	ShopWidget->SetIsShopOpen(true);
	ShopWidget->CloseInv();
	PlayerPawnState = EPlayerState::LOCKED;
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

void APlayerPawn::OpenPauseMenu()
{
	if (!IsValid(PC) || !PauseMenuClass)
		return;

	if (IsValid(PauseMenu) && PauseMenu->IsInViewport())
		return;

	PauseMenu = CreateWidget<UPauseMenu>(PC, PauseMenuClass);

	if (!IsValid(PauseMenu))
		return;

	if (!UGameplayStatics::SetGamePaused(GetWorld(), true))
		return;

	IsDragging = false;

	//Hide gameplay UI
	HideGameplayUI();

	PauseMenu->AddToViewport(100);

	//Disable gameplay input
	FInputModeUIOnly InputMode;

	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = true;
}

void APlayerPawn::HideGameplayUI()
{
	GameplayUIStates.Empty();

	TArray<UUserWidget*> Widgets;

	UWidgetBlueprintLibrary::GetAllWidgetsOfClass(GetWorld(), Widgets, UUserWidget::StaticClass(), true);

	for (UUserWidget* Widget : Widgets)
	{
		if (!IsValid(Widget))
			continue;

		//Store widget visibility
		GameplayUIStates.Add(Widget, Widget->GetVisibility());

		Widget->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void APlayerPawn::RestoreGameplayUI()
{
	for (const auto& WidgetState : GameplayUIStates)
	{
		if (!IsValid(WidgetState.Key) || !WidgetState.Key->IsInViewport())
			continue;

		WidgetState.Key->SetVisibility(WidgetState.Value);
	}

	GameplayUIStates.Empty();
}

void APlayerPawn::SetPlayerState(EPlayerState State)
{
	PlayerPawnState = State;
}

void APlayerPawn::SetIsPatoSelected(bool Selected)
{
	IsPatoSelected = Selected;

	InventoryPanelRef->ToggleInventory(false);
}