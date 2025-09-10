// Copyright Pablo Exposito Palomo.


#include "UI/Inventory/InventoryWidget.h"

#include "LastLawGameplayTags.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/UniformGridPanel.h"
#include "UI/Inventory/InventorySlotViewModel.h"
#include "UI/Inventory/InventorySlotWidget.h"
#include "UI/Inventory/InventoryViewModel.h"
#include "UI/Inventory/ItemTooltipWidget.h"


void UInventoryWidget::NativeConstruct()
{
    Super::NativeConstruct();

    RefreshInventoryWidget();

    if (TooltipWidgetClass && TooltipLayer && !ActiveTooltip)
    {
        ActiveTooltip = CreateWidget<UItemTooltipWidget>(GetWorld(), TooltipWidgetClass);
        if (ActiveTooltip)
        {
            TooltipLayer->AddChild(ActiveTooltip);

            if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(ActiveTooltip->Slot))
            {
                CanvasSlot->SetAutoSize(true);
                CanvasSlot->SetAlignment(FVector2D(0.f, 0.f));
                CanvasSlot->SetPosition(FVector2D::ZeroVector);
            }

            ActiveTooltip->SetVisibility(ESlateVisibility::Collapsed);
        }
    }
}

void UInventoryWidget::RefreshInventoryWidget()
{
    UInventorySlotViewModel* RifleSlotViewModel =
        ViewModel->EquippedSlots[FLastLawGameplayTags::Get().Item_Weapon_Rifle];
    RifleSlotViewModel->AllowedItemTags.AddTag(FLastLawGameplayTags::Get().Item_Weapon_Rifle);
    EquippedRifleSlot->SetData(RifleSlotViewModel);
    BindSlotToTooltip(EquippedRifleSlot);

    UInventorySlotViewModel* ProjectileSlotViewModel =
        ViewModel->EquippedSlots[FLastLawGameplayTags::Get().Item_Projectile];
    ProjectileSlotViewModel->AllowedItemTags.AddTag(FLastLawGameplayTags::Get().Item_Projectile);
    EquippedProjectileSlot->SetData(ProjectileSlotViewModel);
    BindSlotToTooltip(EquippedProjectileSlot);

    UInventorySlotViewModel* HeadSlotViewModel =
        ViewModel->EquippedSlots[FLastLawGameplayTags::Get().Item_Equipment_Head];
    HeadSlotViewModel->AllowedItemTags.AddTag(FLastLawGameplayTags::Get().Item_Equipment_Head);
    EquippedHeadSlot->SetData(HeadSlotViewModel);
    BindSlotToTooltip(EquippedHeadSlot);

    InventoryGrid->ClearChildren();

    const int32 TotalSlots = ViewModel->GetMaxItems();
    const int32 NumRows = TotalSlots / NumColumns;

    TArray<UInventorySlotViewModel*> InventorySlots = ViewModel->Slots;

    int32 Index = 0;
    for (int32 Row = 0; Row < NumRows; Row++)
    {
        for (int32 Col = 0; Col < NumColumns; Col++)
        {
            if (Index >= TotalSlots)
            {
                break;
            }

            UInventorySlotWidget* SlotWidget = CreateWidget<UInventorySlotWidget>(this, InventorySlotWidgetClass);
            if (Index < InventorySlots.Num())
            {
                SlotWidget->SetData(InventorySlots[Index]);
            }
            else
            {
                UInventorySlotViewModel* EmptyViewModel = NewObject<UInventorySlotViewModel>(
                    this, InventorySlotViewModelClass);
                EmptyViewModel->SetData(FInventoryItemInstance());
                SlotWidget->SetData(EmptyViewModel);
            }

            SlotWidget->ViewModel->AllowedItemTags.AddTag(FLastLawGameplayTags::Get().Item);

            BindSlotToTooltip(SlotWidget);

            InventoryGrid->AddChildToUniformGrid(SlotWidget, Row, Col);

            Index++;
        }
    }
}

void UInventoryWidget::HandleShowTooltip(UInventorySlotWidget* SlotWidget, const FVector2D& ScreenPosition)
{
    if (!ActiveTooltip || !SlotWidget) return;

    const UInventorySlotViewModel* SlotViewModel = SlotWidget->ViewModel;
    if (!SlotViewModel || SlotViewModel->IsEmpty()) return;

    ActiveTooltip->SetupFromItem(SlotViewModel->ItemInstance);
    ActiveTooltip->SetVisibility(ESlateVisibility::Visible);

    ActiveTooltip->InvalidateLayoutAndVolatility();
    ActiveTooltip->ForceLayoutPrepass(); // First time TooltipSize = (0, 0). Force calculation.

    if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(ActiveTooltip->Slot))
    {
        // TODO: Configurable Offset base
        FVector2D TooltipPosition = ScreenPosition + FVector2D(4.0f, 4.0f);
        UE_LOG(LogTemp, Log, TEXT("TooltipPosition: %s"), *TooltipPosition.ToString());

        const FVector2D TooltipSize = ActiveTooltip->GetDesiredSize();
        UE_LOG(LogTemp, Log, TEXT("TooltipSize: %s"), *TooltipSize.ToString());

        const UPanelWidget* Parent = ActiveTooltip->GetParent();
        if (!Parent) return;

        const FVector2D ContainerSize = Parent->GetCachedGeometry().GetLocalSize();

        if (TooltipPosition.X + TooltipSize.X > ContainerSize.X)
        {
            TooltipPosition.X = ContainerSize.X - TooltipSize.X;
        }

        if (TooltipPosition.Y + TooltipSize.Y > ContainerSize.Y)
        {
            TooltipPosition.Y = ContainerSize.Y - TooltipSize.Y;
        }

        TooltipPosition.X = FMath::Max(0.f, TooltipPosition.X);
        TooltipPosition.Y = FMath::Max(0.f, TooltipPosition.Y);

        CanvasSlot->SetPosition(TooltipPosition);
    }
}

void UInventoryWidget::HandleHideTooltip()
{
    if (ActiveTooltip)
    {
        ActiveTooltip->SetVisibility(ESlateVisibility::Collapsed);
    }
}

void UInventoryWidget::BindSlotToTooltip(UInventorySlotWidget* InventorySlot)
{
    if (!InventorySlot)
    {
        return;
    }

    InventorySlot->OnRequestTooltip.RemoveAll(this);
    InventorySlot->OnRequestTooltip.AddDynamic(this, &UInventoryWidget::HandleShowTooltip);

    InventorySlot->OnRequestHideTooltip.RemoveAll(this);
    InventorySlot->OnRequestHideTooltip.AddDynamic(this, &UInventoryWidget::HandleHideTooltip);
}