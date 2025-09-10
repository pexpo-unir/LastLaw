// Copyright Pablo Exposito Palomo.


#include "UI/Inventory/InventorySlotWidget.h"

#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/Image.h"
#include "Components/RichTextBlock.h"
#include "UI/Inventory/InventorySlotDragDropOperation.h"
#include "UI/Inventory/InventorySlotViewModel.h"
#include "UI/Inventory/ItemTooltipWidget.h"


void UInventorySlotWidget::SetData(UInventorySlotViewModel* InventorySlotViewModel)
{
    ViewModel = InventorySlotViewModel;

    if (!ViewModel || ViewModel->ItemInstance.IsEmpty())
    {
        ItemIcon->SetVisibility(ESlateVisibility::Hidden);

        QuantityText->SetText(FText::GetEmpty());
        QuantityText->SetVisibility(ESlateVisibility::Collapsed);
        return;
    }

    ItemIcon->SetVisibility(ESlateVisibility::Visible);
    ItemIcon->SetBrushFromTexture(ViewModel->ItemInstance.ItemData->Icon);

    if (ViewModel->ItemInstance.ItemData->bIsStackable)
    {
        QuantityText->SetVisibility(ESlateVisibility::Visible);
        QuantityText->SetText(FText::AsNumber(ViewModel->ItemInstance.Quantity));
    }
    else
    {
        QuantityText->SetVisibility(ESlateVisibility::Collapsed);
        QuantityText->SetText(FText::GetEmpty());
    }

    // TODO: Name, Description, etc
}

FReply UInventorySlotWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    if (InMouseEvent.IsMouseButtonDown(EKeys::LeftMouseButton))
    {
        return UWidgetBlueprintLibrary::DetectDragIfPressed(InMouseEvent, this, EKeys::LeftMouseButton).NativeReply;
    }

    return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void UInventorySlotWidget::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent,
                                                UDragDropOperation*& OutOperation)
{
    if (!ViewModel || ViewModel->IsEmpty()) return;

    UInventorySlotDragDropOperation* DragOp = NewObject<UInventorySlotDragDropOperation>();
    DragOp->SourceViewModel = ViewModel;
    DragOp->SourceWidget = this;

    // TODO: check macro?
    if (DragVisualClass)
    {
        // TODO: Create drag visual class c++
        UUserWidget* VisualDragWidget = CreateWidget<UUserWidget>(GetWorld(), DragVisualClass);
        if (UImage* Image = Cast<UImage>(VisualDragWidget->GetRootWidget()))
        {
            Image->SetBrushFromTexture(ViewModel->ItemInstance.ItemData->Icon);
        }

        DragOp->DefaultDragVisual = VisualDragWidget;
    }

    OutOperation = DragOp;
}

bool UInventorySlotWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
                                        UDragDropOperation* InOperation)
{
    const UInventorySlotDragDropOperation* DragOp = Cast<UInventorySlotDragDropOperation>(InOperation);
    if (!DragOp || !DragOp->SourceViewModel || !ViewModel || DragOp->SourceViewModel == ViewModel)
    {
        return false;
    }

    if (ViewModel->CanSwapWith(DragOp->SourceViewModel))
    {
        ViewModel->SwapWith(DragOp->SourceViewModel);

        // TODO: Upodate Visuals
        SetData(ViewModel);
        DragOp->SourceWidget->SetData(DragOp->SourceViewModel);

        return true;
    }

    return false;
}

void UInventorySlotWidget::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

    if (!ViewModel || ViewModel->IsEmpty())
    {
        return;
    }

    // TODO: If we move the window or rescale it, it doesn't work as expected...
    const FVector2D AbsolutePosition = InGeometry.GetAbsolutePosition(); // Top-Left
    const FVector2D Size = InGeometry.GetLocalSize(); // Size

    UE_LOG(LogTemp, Log, TEXT("AbsolutePosition %s"), *AbsolutePosition.ToString());

    FVector2D LocalTopLeft = UWidgetLayoutLibrary::GetPlayerScreenWidgetGeometry(
        GetPlayerContext().GetPlayerController()).AbsoluteToLocal(AbsolutePosition);

    UE_LOG(LogTemp, Log, TEXT("LocalTopLeft %s"), *LocalTopLeft.ToString());

    const FVector2D BottomRight = LocalTopLeft + Size; // Bottom-Right (desried position)

    // DPI adjustment
    // const float DPI = UWidgetLayoutLibrary::GetViewportScale(this);
    // UE_LOG(LogTemp, Display, TEXT("DPI (current Viewport): %f"), DPI);
    // const FVector2D ScreenPosition = BottomRight / DPI; // DPI adjustment

    OnRequestTooltip.Broadcast(this, BottomRight);
}

void UInventorySlotWidget::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
    Super::NativeOnMouseLeave(InMouseEvent);

    OnRequestHideTooltip.Broadcast();
}