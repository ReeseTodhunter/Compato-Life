#include "BackButtonWidget.h"
#include "Block.h"
#include "Components/Button.h"

void UBackButtonWidget::NativeConstruct()
{
    Super::NativeConstruct();

    ExitButton->OnClicked.AddDynamic(this, &UBackButtonWidget::OnExitButtonPressed);
}

void UBackButtonWidget::OnExitButtonPressed()
{
    if (ParentBlock)
        ParentBlock->ExitMinigame();
}