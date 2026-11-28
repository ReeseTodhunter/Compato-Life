// Fill out your copyright notice in the Description page of Project Settings.


#include "GeneratorButton.h"

#include "Kismet/KismetSystemLibrary.h"

// Sets default values
AGeneratorButton::AGeneratorButton()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Setup the scene root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	//Setup the Genrator's Mesh component
	GeneratorButtonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GeneratorButtonMesh"));
	GeneratorButtonMesh->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void AGeneratorButton::BeginPlay()
{
	Super::BeginPlay();
	
	ButtonLocation = GeneratorButtonMesh->GetRelativeLocation();
	ButtonPressLocation = ButtonLocation + PressOffset;

}

// Called every frame
void AGeneratorButton::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

bool AGeneratorButton::PressedButton()
{
	if (IsButtonPressed)
		return false;

    GeneratorButtonMesh->SetRelativeLocation(ButtonPressLocation);
	IsButtonPressed = true;

	// LatentInfo identifies a multi-frame action and specifies which object and function to notify upon completion
	// We need this since MoveComponentTo takes multiple frames to complete
    FLatentActionInfo LatentInfo;
    LatentInfo.CallbackTarget = this;
    LatentInfo.UUID = 1;
	LatentInfo.Linkage = 0;																			// Enables the completion callback
	LatentInfo.ExecutionFunction = GET_FUNCTION_NAME_CHECKED(AGeneratorButton, ButtonReleased);		// Specifies which function to call when the movement completes


    // Smoothly return to original position
    UKismetSystemLibrary::MoveComponentTo(
		GeneratorButtonMesh,                        // Component to move
		ButtonLocation,                             // Target location
		GeneratorButtonMesh->GetRelativeRotation(), // Target rotation
        true,                                       // Ease Out
        false,                                      // Ease In
        0.15f,                                      // Duration
        true,                                       // Shortest rotation path
        EMoveComponentAction::Move,
        LatentInfo
    );

	return true;
}

void AGeneratorButton::ButtonReleased()
{
	if (!IsButtonPressed)
		return;

	IsButtonPressed = false;
}