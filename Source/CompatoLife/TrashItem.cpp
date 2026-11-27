// Fill out your copyright notice in the Description page of Project Settings.


#include "TrashItem.h"

// Sets default values
ATrashItem::ATrashItem()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Setup the scene root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	//Setup the TrashItem's Mesh component
	Trash = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TrashMesh"));
	Trash->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void ATrashItem::BeginPlay()
{
	Super::BeginPlay();
	
	RandomSeed = FMath::RandRange(0.0f, 10.0f);
}

// Called every frame
void ATrashItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (ElapsedTime > 100.0f)
		ElapsedTime = 0.0f;

	ElapsedTime += DeltaTime;

	FRotator TargetRotation = Root->GetRelativeRotation();
	TargetRotation.Yaw += DeltaTime * 50.0f;

	float Offset = RandomSeed * PI;
	float CurrentHeight = FMath::Sin(ElapsedTime * BobSpeed + Offset) * BobAmp;

	FVector NewPos = BaseLocation;

	NewPos.Z += CurrentHeight;

	SetActorRelativeLocation(NewPos);
	SetActorRelativeRotation(TargetRotation);
}

void ATrashItem::SetStaticMeshComponent(UStaticMesh* Mesh)
{
	Trash->SetStaticMesh(Mesh);
}

void ATrashItem::SetBaseLocation(FVector Location)
{
	BaseLocation = Location;
}