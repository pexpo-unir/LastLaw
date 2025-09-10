// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ItemTooltipWidget.generated.h"

class URichTextBlock;
class UImage;
struct FInventoryItemInstance;
/**
 * 
 */
UCLASS()
class LASTLAW_API UItemTooltipWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    // UPROPERTY(meta=(BindWidget))
    // TObjectPtr<UImage> IconImage;

    UPROPERTY(meta=(BindWidget))
    TObjectPtr<URichTextBlock> NameText;

    UPROPERTY(meta=(BindWidget))
    TObjectPtr<URichTextBlock> TypeText;

    UPROPERTY(meta=(BindWidget))
    TObjectPtr<URichTextBlock> DescriptionText;

    UPROPERTY(meta=(BindWidget))
    TObjectPtr<URichTextBlock> StatsText;

    UFUNCTION(BlueprintCallable)
    void SetupFromItem(const FInventoryItemInstance& ItemInstance);
};