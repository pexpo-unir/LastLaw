// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/DragDropOperation.h"
#include "InventorySlotDragDropOperation.generated.h"

class UInventorySlotViewModel;
class UInventorySlotWidget;

/**
 * 
 */
UCLASS()
class LASTLAW_API UInventorySlotDragDropOperation : public UDragDropOperation
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly)
    TObjectPtr<UInventorySlotViewModel> SourceViewModel;

    UPROPERTY(BlueprintReadOnly)
    TObjectPtr<UInventorySlotWidget> SourceWidget;
};