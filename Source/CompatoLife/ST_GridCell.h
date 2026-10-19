#pragma once

#include "CoreMinimal.h"
#include "Block.h"
#include "ST_GridCell.generated.h"

USTRUCT(BlueprintType)
struct FST_GridCell
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    FIntPoint Coordinates = FIntPoint::ZeroValue;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    TObjectPtr<ABlock> Block = nullptr;
};
