// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/AbilityInputID.h"
#include "Engine/DataAsset.h"

#include "CharacterConfigDataAsset.generated.h"

enum class EAbilityInputID : uint8;
class ULLGameplayAbility;
class UGameplayEffect;

USTRUCT(BlueprintType)
struct FCharacterAbilityEntry
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TSubclassOf<ULLGameplayAbility> AbilityClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    int32 AbilityLevel = 1;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    EAbilityInputID AbilityInputID = EAbilityInputID::None;
};

/**
 * 
 */
UCLASS(BlueprintType)
class LASTLAW_API UCharacterConfigDataAsset : public UDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Config")
    TArray<FCharacterAbilityEntry> Abilities;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Config")
    TArray<TSubclassOf<UGameplayEffect>> StartupGameplayEffects;
};