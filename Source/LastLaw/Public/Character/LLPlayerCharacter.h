// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "GenericTeamAgentInterface.h"
#include "AbilitySystem/AbilityInputID.h"
#include "Character/LLCharacterBase.h"

#include "LLPlayerCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPlayerItemEquippedSignature,
                                             const FGameplayTag&, SlotTag,
                                             const FInventoryItemInstance&, ItemInstance);

/**
 * 
 */
UCLASS()
class LASTLAW_API ALLPlayerCharacter : public ALLCharacterBase, public IGenericTeamAgentInterface
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintAssignable, Category = "Inventory")
    FOnPlayerItemEquippedSignature OnItemEquipped;

    ALLPlayerCharacter(const FObjectInitializer& ObjectInitializer);

    // IDamageableInterface
    virtual void OnHealthChanged_Implementation(float OldHealth, float NewHealth, float Delta, AActor* InInstigator,
                                                AActor* InCauser) override;
    // ~ IDamageableInterface

    // ICharacterControlInterface
    virtual void InputMove(const FVector2D& Direction) override;
    virtual void InputAim() override;
    virtual void InputCancelAim() override;
    virtual FVector GetAimingLocation() const override;
    virtual void InputAttack() override;
    // ~ ICharacterControlInterface

    void InputAbilitySlot(const EAbilityInputID& AbilitySlotInput);

    // IGenericTeamAgentInterface
    virtual FGenericTeamId GetGenericTeamId() const override
    {
        return FGenericTeamId(0);
    }

    // ~ IGenericTeamAgentInterface

protected:
    virtual void BeginPlay() override;

    virtual void HandleItemEquipped(const FGameplayTag& SlotTag, const FInventoryItemInstance& ItemInstance) override;

private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UCameraComponent> TopDownCameraComponent;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USpringArmComponent> CameraBoom;

    void InitializeHUDHealth();

    void SetHUDHealth(const float Health);
};