// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"

#include "LLHUD.generated.h"

class UHUDViewModel;
class UHUDWidget;

DECLARE_LOG_CATEGORY_EXTERN(LogLLHUD, Log, All);

/**
 * 
 */
UCLASS()
class LASTLAW_API ALLHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;

    UFUNCTION(BlueprintCallable)
    void SetHUDVisible(const bool Visible);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "HUD | Widget")
    TSubclassOf<UHUDWidget> HUDWidgetClass;

    UPROPERTY(EditDefaultsOnly, Category="HUD | ViewModel")
    TSubclassOf<UHUDViewModel> HUDViewModelClass;

    UFUNCTION(BlueprintCallable)
    FORCEINLINE UHUDViewModel* GetHUDViewModel() const
    {
        return HUDViewModelInstance;
    }

    UFUNCTION(BlueprintCallable)
    FORCEINLINE UHUDWidget* GetHUDWidget() const
    {
        return HUDWidgetInstance;
    }

private:
    UPROPERTY()
    TObjectPtr<UHUDWidget> HUDWidgetInstance;

    UPROPERTY()
    TObjectPtr<UHUDViewModel> HUDViewModelInstance;
};