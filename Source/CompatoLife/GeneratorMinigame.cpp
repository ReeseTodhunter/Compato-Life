// Fill out your copyright notice in the Description page of Project Settings.


#include "GeneratorMinigame.h"
#include "GeneratorButton.h"
#include "PlayerPawn.h"

#include "MinigameSubsystem.h"
#include "CompatoSaveGame.h"
#include "LevelManager.h"
#include "Block.h"

#include "EngineUtils.h"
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

	////Setup the Panel's Mesh component
	//PanelMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PanelMesh"));
	//PanelMesh->SetupAttachment(Root);

	////Setup the Fuse1's Mesh component
	//FuseMesh1 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Fuse1Mesh"));
	//FuseMesh1->SetupAttachment(Root);

	////Setup the Fuse2's Mesh component
	//FuseMesh2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Fuse2Mesh"));
	//FuseMesh2->SetupAttachment(Root);

	////Setup the InfFuse's Mesh component
	//InfFuseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("InfFuseMesh"));
	//InfFuseMesh->SetupAttachment(Root);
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

	PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(this->InputComponent))
	{
		//EIC->BindAction(IA_LeftClick, ETriggerEvent::Started, this, &AGeneratorMinigame::OnLeftClickStarted);
		//EIC->BindAction(IA_LeftClick, ETriggerEvent::Completed, this, &AGeneratorMinigame::OnLeftClickCompleted);
	}

	//Fuse1Blown = false;
	//Fuse2Blown = false;

	//FuseMesh1->SetVisibility(false);
	//FuseMesh2->SetVisibility(false);

	//FuseMesh1->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	//FuseMesh2->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

	SetActorTickEnabled(false);
	ULevelManager* LM = GetGameInstance()->GetSubsystem<ULevelManager>();
	if (IsValid(LM) && LM->IsGameplayStarted)
		LM->RegisterGameplayActor(this);
}

void AGeneratorMinigame::GeneratorSaveData(UCompatoSaveGame* Save) const
{
	if (!IsValid(Save) || !IsValid(MinigameSubsystem))
		return;

	FSavedGenerator& Data = Save->SavedGenerator;
	Data.CurrentTick = CurrentTick;
	//Data.Fuse1Blown = Fuse1Blown;
	//Data.Fuse2Blown = Fuse2Blown;
	Data.IsActive = MinigameSubsystem->GetIsAptMinigameActive()
		&& MinigameSubsystem->GetActiveAptMinigame() == EAptMinigameType::Generator;
}

void AGeneratorMinigame::InitializeGenerator(UCompatoSaveGame* Save)
{
	// Every reload starts in the building view
	MinigameSubsystem->SetIsMinigameZoomedIn(false);
	MinigameSubsystem->SetIsAptMinigameActive(false);
	MinigameSubsystem->ResetActiveAptMinigame();

	CurrentTick = GeneratorTickSize;
	//Fuse1Blown = false;
	//Fuse2Blown = false;
	//IsDragging = false;

	if (IsValid(Save) && Save->SaveVersion >= 2)
	{
		const FSavedGenerator& Data = Save->SavedGenerator;
		CurrentTick = FMath::Clamp(Data.CurrentTick, 0.0f, GeneratorTickSize);
		//Fuse1Blown = Data.Fuse1Blown;
		//Fuse2Blown = Data.Fuse2Blown;

		if (Data.IsActive)
			MinigameSubsystem->StartGroupMinigame(EAptMinigameType::Generator);
	}

	//FuseMesh1->SetVisibility(Fuse1Blown);
	//FuseMesh2->SetVisibility(Fuse2Blown);

	float Alpha = GeneratorTickSize > 0.0f ? CurrentTick / GeneratorTickSize : 0.0f;
	CurrentRotation = FMath::Lerp(MaxGaugeRotation.Y, DefaultGaugeRotation.Y, Alpha);
	GaugeMesh->SetRelativeRotation(FRotator(CurrentRotation, 180.0f, 0.0f));

	SetActorTickEnabled(GeneratorTickSize > 0.0f);
}

// Called every frame
void AGeneratorMinigame::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	float GaugeRotationAlpha = CurrentTick / GeneratorTickSize;
	float TargetRotation = FMath::Lerp(MaxGaugeRotation.Y, DefaultGaugeRotation.Y, GaugeRotationAlpha);

	CurrentRotation = FMath::FInterpTo(CurrentRotation, TargetRotation, DeltaTime, 4.5f);
	GaugeMesh->SetRelativeRotation(FRotator(CurrentRotation, 180.0f, 0.0f));

	//if (IsDragging)
	//	DragFuse();

	if (MinigameSubsystem->GetIsAptMinigameActive())
		return;

	if (CurrentTick < 0)
	{
		MinigameSubsystem->StartGroupMinigame(EAptMinigameType::Generator);
		APlayerPawn* Pawn = Cast<APlayerPawn>(PC->GetPawn());
			Pawn->EndBlockSelected();
		StartGame();
	}
	else
	{
		CurrentTick -= DeltaTime;
	}

}

void AGeneratorMinigame::OnLeftClickStarted()
{
	//if (!MinigameSubsystem->GetIsAptMinigameActive() || IsDragging)
	//	return;

	//UPrimitiveComponent* HitComponent = GetHitComponent();

	//if (HitComponent != InfFuseMesh)
	//	return;

	//if (!Fuse1Blown && !Fuse2Blown)
	//	return;

	//DraggedFuse = NewObject<UStaticMeshComponent>(this);
	//DraggedFuse->SetStaticMesh(InfFuseMesh->GetStaticMesh());
	//DraggedFuse->SetMobility(EComponentMobility::Movable);

	//for (int32 i = 0; i < InfFuseMesh->GetNumMaterials(); i++)
	//{
	//	DraggedFuse->SetMaterial(i, InfFuseMesh->GetMaterial(i));
	//}

	//DraggedFuse->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	//DraggedFuse->SetupAttachment(Root);
	//DraggedFuse->RegisterComponent();

	//DraggedFuse->SetWorldTransform(InfFuseMesh->GetComponentTransform());

	//IsDragging = true;
}

void AGeneratorMinigame::DragFuse()
{
	//if (!IsValid(DraggedFuse) || !IsValid(PC))
	//	return;

	//FVector RayOrigin;
	//FVector RayDirection;

	//if (!PC->DeprojectMousePositionToWorld(RayOrigin, RayDirection))
	//	return;

	//if (FMath::IsNearlyZero(RayDirection.Y))
	//	return;

	//FVector PlaneOrigin = DraggedFuse->GetComponentLocation();
	//FVector PlaneNormal = FVector(0.0f, 1.0f, 0.0f);

	//FVector MousePosition = FMath::LinePlaneIntersection(RayOrigin, RayOrigin + RayDirection * 10000.0f, PlaneOrigin, PlaneNormal);

	//DraggedFuse->SetWorldLocation(MousePosition);
}

void AGeneratorMinigame::OnLeftClickCompleted()
{
	//if (!IsDragging)
	//	return;

	//UPrimitiveComponent* HitComponent = GetHitComponent();

	//if (HitComponent == FuseMesh1 && Fuse1Blown)
	//{
	//	Fuse1Blown = false;

	//	FuseMesh1->SetVisibility(false);
	//}
	//else if (HitComponent == FuseMesh2 && Fuse2Blown)
	//{
	//	Fuse2Blown = false;

	//	FuseMesh2->SetVisibility(false);
	//}

	//if (IsValid(DraggedFuse))
	//{
	//	DraggedFuse->DestroyComponent();
	//	DraggedFuse = nullptr;
	//}

	//IsDragging = false;
}

void AGeneratorMinigame::OnLeftClickGeneratorButton()
{
	//if (Fuse1Blown || Fuse2Blown)
	//	return;

	if (!IsValid(GeneratorButton) || !GeneratorButton->PressedButton())
		return;

	CurrentTick += TickRate;
	CurrentTick = FMath::Clamp(CurrentTick, 0.0f, GeneratorTickSize);

	if (CurrentTick == GeneratorTickSize && MinigameSubsystem->GetIsAptMinigameActive())
		ResolveGame();
}

void AGeneratorMinigame::StartGame()
{
	//if (FMath::RandBool())
	//{
	//	//Change this later to reflect new blown fuse mesh
	//	FuseMesh1->SetVisibility(true);
	//	FuseMesh2->SetVisibility(true);

	//	Fuse1Blown = true;
	//	Fuse2Blown = true;

	//}
	//else
	//{
	//	if (FMath::RandBool())
	//	{
	//		//Change this later to reflect new blown fuse mesh
	//		FuseMesh1->SetVisibility(true);
	//		Fuse1Blown = true;
	//	}
	//	else
	//	{
	//		//Change this later to reflect new blown fuse mesh
	//		FuseMesh2->SetVisibility(true);
	//		Fuse2Blown = true;
	//	}
	//}
}

void AGeneratorMinigame::ResolveGame()
{
	if (!IsValid(MinigameSubsystem) || !MinigameSubsystem->GetIsAptMinigameActive() || MinigameSubsystem->GetActiveAptMinigame() != EAptMinigameType::Generator)
		return;

	MinigameSubsystem->SetIsAptMinigameActive(false);
	MinigameSubsystem->ResetActiveAptMinigame();

	for (TActorIterator<ABlock> Block(GetWorld()); Block; ++Block)
		Block->OnGeneratorRepaired();
}

UPrimitiveComponent* AGeneratorMinigame::GetHitComponent()
{
	FVector RayOrigin;
	FVector RayDirection;

	if (!PC->DeprojectMousePositionToWorld(RayOrigin, RayDirection))
		return nullptr;

	FVector TraceEnd = RayOrigin + (RayDirection * 10000.0f);
	FHitResult Hit;

	PC->GetWorld()->LineTraceSingleByChannel(Hit, RayOrigin, TraceEnd, ECC_Visibility);

	return Hit.GetComponent();
}