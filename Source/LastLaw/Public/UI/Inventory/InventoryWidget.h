// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventoryWidget.generated.h"

class UCanvasPanel;
class UItemTooltipWidget;
class UInventorySlotViewModel;
class UInventoryViewModel;
class UInventorySlotWidget;
class UUniformGridPanel;

/**
 * 
 */
UCLASS()
class LASTLAW_API UInventoryWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ExposeOnSpawn))
    TObjectPtr<UInventoryViewModel> ViewModel;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UUniformGridPanel> InventoryGrid;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UInventorySlotWidget> EquippedRifleSlot;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UInventorySlotWidget> EquippedProjectileSlot;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UInventorySlotWidget> EquippedHeadSlot;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory | Slots")
    TSubclassOf<UInventorySlotWidget> InventorySlotWidgetClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory | Slots")
    TSubclassOf<UInventorySlotViewModel> InventorySlotViewModelClass;

    virtual void NativeConstruct() override;

    UFUNCTION()
    void RefreshInventoryWidget();

protected:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory | Slots")
    int32 NumColumns = 5;

    UFUNCTION()
    void HandleShowTooltip(UInventorySlotWidget* SlotWidget, const FVector2D& ScreenPosition);

    UFUNCTION()
    void HandleHideTooltip();

    /**
     * Binds the tooltip-related delegates of the given inventory slot widget.
     * 
     * This method connects the slot's tooltip request events to the inventory UI logic,
     * allowing the container (e.g., WBP_Inventory) to handle tooltip creation, positioning, and visibility.
     * 
     * @param InventorySlot The inventory slot widget that will trigger tooltip events.
     */
    void BindSlotToTooltip(UInventorySlotWidget* InventorySlot);

private:
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UCanvasPanel> TooltipLayer;

    UPROPERTY(EditDefaultsOnly, Category="Inventory | Tooltip")
    TSubclassOf<UItemTooltipWidget> TooltipWidgetClass;

    UPROPERTY()
    TObjectPtr<UItemTooltipWidget> ActiveTooltip = nullptr;
};