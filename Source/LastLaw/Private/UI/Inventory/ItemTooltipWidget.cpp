// Copyright Pablo Exposito Palomo.


#include "UI/Inventory/ItemTooltipWidget.h"

#include "Components/RichTextBlock.h"
#include "Inventory/InventoryItemInstance.h"

void UItemTooltipWidget::SetupFromItem(const FInventoryItemInstance& ItemInstance)
{
    if (!ensure(ItemInstance.ItemData))
    {
        return;
    }

    //IconImage->SetBrushFromTexture(ItemInstance.ItemData->Icon);
    NameText->SetText(ItemInstance.ItemData->DisplayName);

    // TODO: Think better solution. Default.Size16 could be changed in the future by a designer...
    const FString FullTag = ItemInstance.ItemData->ItemTag.ToString();
    FString TagSuffix;
    FullTag.Split(TEXT("."), nullptr, &TagSuffix, ESearchCase::IgnoreCase, ESearchDir::FromEnd);

    const FString RichTextString = FString::Printf(TEXT("<Default.Size16>%s</>"), *TagSuffix);
    TypeText->SetText(FText::FromString(RichTextString));

    const FText DescriptionRichText =
        FText::Format(FText::FromString("<Default.Size16>{0}</>"), ItemInstance.ItemData->Description);
    DescriptionText->SetText(DescriptionRichText);
    //StatsText->SetText(ItemInstance.GetFormattedStats());
}