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
	TrashMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BlockMesh"));
	TrashMesh->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void ATrashItem::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ATrashItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

