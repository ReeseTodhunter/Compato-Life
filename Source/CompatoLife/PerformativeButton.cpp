// Fill out your copyright notice in the Description page of Project Settings.


#include "PerformativeButton.h"

// Inherits from UButton and rebuilds itself (basically just begin play with a bunch or reassignments)
TSharedRef<SWidget> UPerformativeButton::RebuildWidget()
{
    TSharedRef<SWidget> BuiltWidget = Super::RebuildWidget();

    OnHovered.AddUniqueDynamic(this, &UPerformativeButton::HandleHovered);
    OnUnhovered.AddUniqueDynamic(this, &UPerformativeButton::HandleUnhovered);
    OnPressed.AddUniqueDynamic(this, &UPerformativeButton::HandlePress);
    OnReleased.AddUniqueDynamic(this, &UPerformativeButton::HandleRelease);

	// Start the animation ticker if not in design time and if the ticker is not already active (basically calls funciton on each frame)
    if (!IsDesignTime() && !AnimationTickHandle.IsValid())
    {
        AnimationTickHandle = FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateUObject(this, &UPerformativeButton::UpdateAnimation), 0.0f);
    }

    return BuiltWidget;
}

void UPerformativeButton::HandleHovered()
{
    bIsHovered = true;
}

void UPerformativeButton::HandleUnhovered()
{
    bIsHovered = false;
}

void UPerformativeButton::HandlePress()
{
    bIsPressed = true;
    ReleasePop = 0.0f;
}

void UPerformativeButton::HandleRelease()
{
    bIsPressed = false;

    if (bIsHovered)
        ReleasePop = 0.12f;
}

bool UPerformativeButton::UpdateAnimation(float DeltaTime)
{
    float TargetScale = 1.0f;

    if (bIsPressed)
        TargetScale = 0.94f;
    else if (bIsHovered)
        TargetScale = HoverScale;

    CurrentScale = FMath::FInterpTo(CurrentScale, TargetScale, DeltaTime, 20.0f);
    ReleasePop = FMath::FInterpTo(ReleasePop, 0.0f, DeltaTime, 10.0f);

    float FinalScale = CurrentScale + ReleasePop;

    SetRenderScale(FVector2D(FinalScale, FinalScale));

    if (bIsHovered && !bIsPressed)
    {
        HoverTime += DeltaTime;

        float OffsetY = FMath::Sin(HoverTime * HoverFrequency) * HoverMovementAmount;
        float OffsetX = FMath::Cos(HoverTime * HoverFrequency) * HoverMovementAmount;

        SetRenderTranslation(FVector2D(OffsetX, OffsetY));
    }
    else
    {
        HoverTime = 0.0f;

        SetRenderTranslation(FVector2D(0.0f, 0.0f));
    }

    return true;
}

// ReleaseSlateResources is called when the widget is being released, such as when the button is destroyed or removed from the UI.
void UPerformativeButton::ReleaseSlateResources(bool bReleaseChildren)
{
    FTSTicker::RemoveTicker(AnimationTickHandle);

    AnimationTickHandle.Reset();

    Super::ReleaseSlateResources(bReleaseChildren);
}