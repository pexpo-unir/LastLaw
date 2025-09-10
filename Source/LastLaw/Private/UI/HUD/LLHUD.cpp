// Copyright Pablo Exposito Palomo.


#include "UI/HUD/LLHUD.h"

#include "Blueprint/UserWidget.h"
#include "UI/HUD/HUDViewModel.h"
#include "UI/HUD/HUDWidget.h"

DEFINE_LOG_CATEGORY(LogLLHUD);

void ALLHUD::BeginPlay()
{
    Super::BeginPlay();

    if (HUDViewModelClass)
    {
        HUDViewModelInstance = NewObject<UHUDViewModel>(this, HUDViewModelClass);
    }
    else
    {
        UE_LOG(LogLLHUD, Error, TEXT("No HUD ViewModel Class."));
    }

    if (HUDWidgetClass)
    {
        if (APlayerController* PlayerController = GetOwningPlayerController())
        {
            HUDWidgetInstance = CreateWidget<UHUDWidget>(PlayerController, HUDWidgetClass);
            HUDWidgetInstance->SetViewModel(HUDViewModelInstance);
            HUDWidgetInstance->AddToViewport();
        }
        else
        {
            UE_LOG(LogLLHUD, Error, TEXT("No player controller."));
        }
    }
    else
    {
        UE_LOG(LogLLHUD, Error, TEXT("No HUD Widget Class."));
    }
}

void ALLHUD::SetHUDVisible(const bool Visible)
{
    if (bShowHUD == Visible)
    {
        return;
    }

    bShowHUD = Visible;

    if (HUDWidgetInstance)
    {
        HUDWidgetInstance->SetVisibility(bShowHUD ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
    }
}