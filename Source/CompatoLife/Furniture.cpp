// Fill out your copyright notice in the Description page of Project Settings.


#include "Furniture.h"

#include "FurnitureData.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"

// Sets default values
AFurniture::AFurniture()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Setup the scene root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	//Setup the Funiture's Mesh component
	FurnitureMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FurnitureMesh"));
	FurnitureMesh->SetupAttachment(Root);

	//Setup the Funiture's collider
	HitBox = CreateDefaultSubobject<UBoxComponent>(TEXT("HitBox"));
	HitBox->SetupAttachment(Root);
	HitBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	HitBox->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

// Called when the game starts or when spawned
void AFurniture::BeginPlay()
{
	Super::BeginPlay();

	StartPosition = Root->GetRelativeLocation();
}

// Called every frame
void AFurniture::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AFurniture::SetFurniture(UFurnitureData* Furniture)
{
	if (!IsValid(Furniture))
	{
		return;
	}
	if (!IsValid(Furniture->GetModel()))
	{
		return;
	}

	FurnitureMesh->SetStaticMesh(Furniture->GetModel());
	SetActorRelativeLocation(StartPosition + Furniture->GetOffset());
	FurnitureType = Furniture->GetFurnitureType();
}