// Fill out your copyright notice in the Description page of Project Settings.


#include "Furniture.h"

#include "FurnitureData.h"
#include "Block.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "NiagaraComponent.h"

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

	//Get and store furniture owner
	Home = Cast<ABlock>(GetOwner());
}

// Called every frame
void AFurniture::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	CurrentScale = GetActorScale();

	if (CurrentScale != TargetScale && !LockedScale)
	{
		FVector NewScale = FMath::VInterpConstantTo(CurrentScale, TargetScale, DeltaTime, ScaleSpeed);
		SetActorScale3D(NewScale);
	}
	else if (Shrinking)
	{
		//Update the Furniture Mesh ,Location and Type
		FurnitureMesh->SetStaticMesh(FurnitureData->GetModel());
		
		FTransform NewTransform = FurnitureData->GetFurnitureTransform();
		NewTransform.SetScale3D(CurrentScale);

		SetActorRelativeTransform(NewTransform);

		int32 NumOfMeshMaterials = FurnitureMesh->GetMaterials().Num();

		if (!FurnitureMaterials.IsEmpty())
		{
			for (int32 i = 0; i < FurnitureMaterials.Num(); ++i)
			{
				if (i >= NumOfMeshMaterials)
				{
					i = FurnitureMaterials.Num();
					continue;
				}

				FurnitureMesh->SetMaterial(i, FurnitureMaterials[i]);
			}
		}

		//Update the transform interactions happen at and the interaction animation
		InteractionTransform = FurnitureData->GetInteractionTransform();
		InteractionAnimation = FurnitureData->GetInteractionAnimation();
	
		Shrinking = false;
		TargetScale = FurnitureData->GetFurnitureTransform().GetScale3D();
	}
	else
	{
		if (!ConnectedFurniture.IsEmpty())
		{
			for (int32 i = 0; i < ConnectedFurniture.Num(); ++i)
			{
				if (IsValid(ConnectedFurniture[i]))
				{
					ConnectedFurniture[i]->SetLockedScale(false);
				}
			}
		}
	}
}

void AFurniture::SetFurniture(UFurnitureData* Furniture)
{
	if (!IsValid(Furniture) || !IsValid(Furniture->GetModel()) || !IsValid(Furniture->GetInteractionAnimation()))
	{
		return;
	}
	//Update the stored FurnitureData, type and score
	FurnitureData = Furniture;
	FurnitureType = Furniture->GetFurnitureType();
	FurnitureScore = Furniture->GetFurnitureScore();
	FurnitureMaterials = Furniture->GetFurnitureMaterials();

	OriginalScale = GetActorScale();
	TargetScale = GetActorScale() * 0.1;
	Shrinking = true;
	if (!ConnectedFurniture.IsEmpty())
	{
		for (int32 i = 0; i < ConnectedFurniture.Num(); ++i)
		{
			if (IsValid(ConnectedFurniture[i]))
			{
				ConnectedFurniture[i]->SetLockedScale(true);
			}
		}
	}

	if (FurnitureType == EFurnitureType::Mirror)
	{
		HitBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void AFurniture::AddToConnectedFurniture(AFurniture* Furniture)
{
	if (!IsValid(Furniture))
	{
		return;
	}

	ConnectedFurniture.AddUnique(Furniture);
}

EFurnitureType AFurniture::GetFurnitureType() const
{
	return FurnitureType;
}

int32 AFurniture::GetFurnitureScore() const
{
	return FurnitureScore;
}

void AFurniture::SetLockedScale(bool Locked)
{
	LockedScale = Locked;
}