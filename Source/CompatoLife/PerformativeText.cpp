// Fill out your copyright notice in the Description page of Project Settings.

#include "PerformativeText.h"

#include "SettingsSubsystem.h"

#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Framework/Application/SlateApplication.h"
#include "Fonts/FontMeasure.h"
#include "Rendering/SlateRenderer.h"
#include "Rendering/DrawElements.h"
#include "Widgets/Text/STextBlock.h"

// Internal Slate widget that will draw the animated text.
class SPerformativeText : public STextBlock
{
public:
    // Initialise normal text behaviour and enable ticking.
    void Construct(const STextBlock::FArguments& InArgs)
    {
        STextBlock::Construct(InArgs);
        SetCanTick(true);
    }

    // Copy animation settings from the UPerformativeText widget.
    void SetAnimationSettings(bool Enabled, float InAmount, float InSpeed, float InLetterOffset)
    {
        Animate = Enabled;
        Amount = InAmount;
        Speed = InSpeed;
        PhaseOffset = InLetterOffset;

        // Request a redraw when settings change, including when animation is disabled.
        Invalidate(EInvalidateWidgetReason::Paint);
    }

    // Advance the animation clock and request a repaint while animation is enabled.
    virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override
    {
        STextBlock::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);

        if (Animate)
        {
            AnimationTime += InDeltaTime;
            Invalidate(EInvalidateWidgetReason::Paint);
        }
    }

    // Draw each character with its own vertical offset.
    virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool ParentEnabled) const override
    {
        // Use normal text rendering when animation is disabled.
        if (!Animate)
            return STextBlock::OnPaint(Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, ParentEnabled);

        // Read the current text and font.
        const FString DisplayText = GetText().ToString();
        const FSlateFontInfo FontInfo = GetFont();

        // Get Unreal's service for measuring text widths.
        const TSharedRef<FSlateFontMeasure> FontMeasure = FSlateApplication::Get().GetRenderer()->GetFontMeasureService();

        // Combine the text colour with the inherited widget tint.
        const FLinearColor Tint = GetColorAndOpacity().GetColor(InWidgetStyle) * InWidgetStyle.GetColorAndOpacityTint();

        // Allow smooth movement between pixels.
        ESlateDrawEffect DrawEffects = ESlateDrawEffect::NoPixelSnapping;

        if (!ShouldBeEnabled(ParentEnabled))
            DrawEffects |= ESlateDrawEffect::DisabledEffect;

        for (int32 Index = 0; Index < DisplayText.Len(); ++Index)
        {
            // Extract the current character.
            const FString Letter = DisplayText.Mid(Index, 1);

            // Estimate its horizontal position using the text prefix.
            const FVector2D PrefixSize = FontMeasure->Measure(DisplayText.Left(Index + 1), FontInfo);
            const FVector2D LetterSize = FontMeasure->Measure(Letter, FontInfo);
            const float OffsetX = PrefixSize.X - LetterSize.X;

            // Give each character a stable phase and a slightly different movement speed.
            const float LetterPhase = FMath::Frac(FMath::Sin((Index + 1) * 17.9295f) * 4378.0257f);
            const float LetterSpeed = 0.8f + 0.4f * FMath::Abs(FMath::Sin((Index + 1) * 6.483f));

            // Move characters independently instead of advancing evenly along a wave.
            const float OffsetY = FMath::Sin(AnimationTime * Speed * LetterSpeed + LetterPhase * 2.0f * PI) * Amount;

            // Create the drawing geometry for this character.
            const FGeometry LetterGeometry = AllottedGeometry.MakeChild(LetterSize, FSlateLayoutTransform(FVector2D(OffsetX, OffsetY)));

            // Draw the character using its font, colour and animated position.
            FSlateDrawElement::MakeText(OutDrawElements, LayerId, LetterGeometry.ToPaintGeometry(), Letter, FontInfo, DrawEffects, Tint);
        }

        return LayerId;
    }

private:

    bool Animate = true;

    float AnimationTime = 0.0f;
    float Amount = 1.5f;
    float Speed = 3.0f;
    float PhaseOffset = 0.5f;
};


// Create our Slate widget and connect it to UTextBlock's existing functionality.
TSharedRef<SWidget> UPerformativeText::RebuildWidget()
{
    TSharedRef<SPerformativeText> CustomText = SNew(SPerformativeText);

    //Connect inherited TextBlock functionality
    MyTextBlock = CustomText;

    //Subscribe to global text animation settings
    if (!IsDesignTime())
    {
        if (UWorld* World = GetWorld())
        {
            if (UGameInstance* GI = World->GetGameInstance())
            {
                SettingsSubsystem = GI->GetSubsystem<USettingsSubsystem>();

                if (SettingsSubsystem.IsValid())
                {
                    SettingsSubsystem->OnUIAnimationsChanged.AddUniqueDynamic(this, &UPerformativeText::HandleTextAnimateChanged);

                    HandleTextAnimateChanged(SettingsSubsystem->GetTextAnimated());
                }
            }
        }
    }

    return CustomText;
}

void UPerformativeText::SynchronizeProperties()
{
    //Apply normal TextBlock settings
    Super::SynchronizeProperties();

    //Apply text animation settings
    HandleTextAnimateChanged(GlobalAnimationsEnabled);
}

void UPerformativeText::HandleTextAnimateChanged(bool Enabled)
{
    //Store global animation state
    GlobalAnimationsEnabled = Enabled;

    if (MyTextBlock.IsValid())
    {
        TSharedPtr<SPerformativeText> CustomText =
            StaticCastSharedPtr<SPerformativeText>(MyTextBlock);

        //Apply individual and global animation settings
        CustomText->SetAnimationSettings(AnimateLetters && GlobalAnimationsEnabled, MovementAmount, MovementSpeed, LetterOffset);
    }
}

void UPerformativeText::ReleaseSlateResources(bool bReleaseChildren)
{
    //Unsubscribe from global text animation settings
    if (SettingsSubsystem.IsValid())
    {
        SettingsSubsystem->OnUIAnimationsChanged.RemoveDynamic(
            this, &UPerformativeText::HandleTextAnimateChanged);
    }

    SettingsSubsystem.Reset();

    //Release Slate resources
    Super::ReleaseSlateResources(bReleaseChildren);
}