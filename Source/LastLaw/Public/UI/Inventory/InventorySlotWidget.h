// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventorySlotWidget.generated.h"

class URichTextBlock;
class UInventorySlotViewModel;
class UImage;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnRequestTooltipSignature, UInventorySlotWidget*, SlotWidget,
                                             const FVector2D&, ScreenPosition);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRequestHideTooltipSignature);


/**
 * 
 */
UCLASS()
class LASTLAW_API UInventorySlotWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintAssignable, Category = "Inventory Slot | Tooltip")
    FOnRequestTooltipSignature OnRequestTooltip;

    UPROPERTY(BlueprintAssignable, Category = "Inventory Slot | Tooltip")
    FOnRequestHideTooltipSignature OnRequestHideTooltip;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ExposeOnSpawn), Category="Inventory Slot")
    TObjectPtr<UInventorySlotViewModel> ViewModel;

    UFUNCTION(BlueprintCallable, Category="Inventory Slot")
    void SetData(UInventorySlotViewModel* InventorySlotViewModel);

protected:
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UImage> ItemIcon;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<URichTextBlock> QuantityText;

    // TODO: Name, Description, etc

    // Drag and Drop

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory | Drag & Drop", meta=(ExposeOnSpawn))
    TSubclassOf<UUserWidget> DragVisualClass;

    virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

    virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent,
                                      UDragDropOperation*& OutOperation) override;

    virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
                              UDragDropOperation* InOperation) override;

    // Hover

    virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

    virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
};