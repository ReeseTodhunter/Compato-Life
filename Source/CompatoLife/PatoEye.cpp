// Fill out your copyright notice in the Description page of Project Settings.


#include "PatoEye.h"
#include "Pato.h"

// Sets default values for this component's properties
UPatoEye::UPatoEye()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UPatoEye::BeginPlay()
{
	Super::BeginPlay();

	PatoRef = Cast<APato>(GetOwner());

	RandomBlinkTimer = FMath::FRandRange(MinMaxRandomTimer.X, MinMaxRandomTimer.Y);
}

// Called every frame
void UPatoEye::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (BlinkActive)
		return;

	if (RandomBlinkTimer < 0)
		StartBlink();
	else
		RandomBlinkTimer -= DeltaTime;
}

void UPatoEye::Setup()
{
	USkeletalMeshComponent* PatoMesh = PatoRef->GetPatoMesh();
	EyeMat = PatoMesh->CreateAndSetMaterialInstanceDynamic(2);
}

void UPatoEye::StartBlink()
{
	UE_LOG(LogTemp, Warning, TEXT("BlinkCalled"));

	BlinkActive = true;

	float RandomBlink = FMath::RandBool() ? 0.0f : 2.0f;

	EyeMat->SetScalarParameterValue(FName("Eyes"), RandomBlink);

	GetWorld()->GetTimerManager().SetTimer(InBlinkTimer, this, &UPatoEye::FinishBlink, 0.25f, false);
}

void UPatoEye::FinishBlink()
{
	EyeMat->SetScalarParameterValue(FName("Eyes"), 1.0f);

	RandomBlinkTimer = FMath::FRandRange(MinMaxRandomTimer.X, MinMaxRandomTimer.Y);

	BlinkActive = false;
}

