// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"

#include "CharacterReactionColorData.generated.h"

UENUM(BlueprintType)
enum class ECharacterReaction : uint8
{
    Friendly,
    Enemy,
    Neutral
};

/**
 * 
 */
UCLASS(BlueprintType)
class LASTLAW_API UCharacterReactionColorData : public UDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FLinearColor FriendlyColor = FLinearColor::Green;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FLinearColor EnemyColor = FLinearColor::Red;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FLinearColor NeutralColor = FLinearColor::Gray;

    UFUNCTION(BlueprintPure, Category="Reaction Colors")
    FLinearColor GetColorForReaction(const ECharacterReaction Reaction) const
    {
        switch (Reaction)
        {
            case ECharacterReaction::Friendly:
                return FriendlyColor;
            case ECharacterReaction::Enemy:
                return EnemyColor;
            case ECharacterReaction::Neutral:
                return NeutralColor;
            default:
                return NeutralColor;
        }
    }
};