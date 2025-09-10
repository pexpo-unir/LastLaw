// Copyright Pablo Exposito Palomo.

#pragma once

#include "AbilitySystemInterface.h"
#include "CoreMinimal.h"
#include "CharacterControlInterface.h"
#include "GameplayEffect.h"
#include "DamageSystem/DamageableInterface.h"
#include "Data/CharacterReactionColorData.h"
#include "GameFramework/Character.h"
#include "Inventory/InventoryInterface.h"
#include "Inventory/InventoryItemInstance.h"

#include "LLCharacterBase.generated.h"

class UCharacterConfigDataAsset;
class UCharacterReactionColorData;
class UAimSystemComponent;
class UMantleComponent;
class UCombatAttributeSet;
class ULLAbilitySystemComponent;
class UCharacterAttributeSet;
class UInventoryItemData;
class UInventoryComponent;
class UMotionWarpingComponent;

DECLARE_LOG_CATEGORY_EXTERN(LogLLCharacterBase, Log, All);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCharacterOutOfHealth);

UCLASS(Abstract)
class LASTLAW_API ALLCharacterBase : public ACharacter, public IInventoryInterface, public IAbilitySystemInterface,
                                     public IDamageableInterface, public ICharacterControlInterface,
                                     public IGameplayTagAssetInterface
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintAssignable, Category="Character Events")
    FOnCharacterOutOfHealth OnCharacterOutOfHealth;

    ALLCharacterBase(const FObjectInitializer& ObjectInitializer);

    UPROPERTY(Category="Character Aim", EditAnywhere, BlueprintReadWrite, meta=(ClampMin="0", UIMin="0"))
    float AimDistance = 5000.0f;

    /**
     * Checks whether the character is currently in the aiming state.
     *
     * This function queries the Ability System Component's Gameplay Tags to determine
     * if the character has the "State.Aiming" tag applied, which indicates that the
     * character is actively aiming.
     *
     * @return true if the character has the "State.Aiming" tag; false otherwise.
     */
    UFUNCTION(BlueprintCallable)
    bool IsAiming() const;


    UFUNCTION(BlueprintCallable)
    bool EquipItem(const FGameplayTag& SlotTag, const FInventoryItemInstance& ItemInstance);

    virtual UInventoryComponent* GetInventoryComponent() const override;

    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

    UFUNCTION(BlueprintPure, Category = "Character Abilities")
    ULLAbilitySystemComponent* GetLastLawAbilitySystemComponent() const;

    // IDamageableInterface
    virtual void OnHealthChanged_Implementation(float OldHealth, float NewHealth, float Delta, AActor* InInstigator,
                                                AActor* InCauser) override;
    virtual void OnOutOfHealth_Implementation() override;
    // ~ IDamageableInterface

    // ICharacterControlInterface
    virtual void InputMove(const FVector2D& Direction) override;
    virtual void InputStopMove() override;
    virtual void InputJump() override;
    virtual void InputCrouch() override;
    virtual void InputAim() override;
    virtual void InputCancelAim() override;
    virtual FVector GetAimingLocation() const override;
    virtual void InputAttack() override;
    // ~ ICharacterControlInterface

    // IGameplayTagAssetInterface
    virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;
    virtual bool HasMatchingGameplayTag(FGameplayTag TagToCheck) const override;
    virtual bool HasAllMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const override;
    virtual bool HasAnyMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const override;
    // ~ IGameplayTagAssetInterface

    UPROPERTY()
    TObjectPtr<UCharacterAttributeSet> CharacterAttributes;

    UPROPERTY()
    TObjectPtr<UCombatAttributeSet> CombatAttributes;

    UPROPERTY(Category="Character Combat", EditAnywhere)
    TObjectPtr<UAnimMontage> HitReactMontage;

    UPROPERTY(Category="Character Combat", EditAnywhere)
    TObjectPtr<UAnimMontage> DeathMontage;

    FOnMontageEnded DeathMontageEndedDelegate;

    bool GetIsTryingToMove() const;

    void AddOrUpdateWarpTargetFromLocation(const FName WarpTargetName, const FVector& TargetLocation) const;

    UMantleComponent* GetMantleComponent() const;

    UAimSystemComponent* GetAimSystemComponent() const;

    UFUNCTION(BlueprintCallable)
    TMap<FGameplayTag, AActor*> GetEquippedItems() const;

    UFUNCTION(BlueprintCallable)
    TMap<FGameplayTag, UInventoryItemData*> GetEquippedItemsData() const;

    FORCEINLINE void SetAimYaw(const float NewAimYaw)
    {
        AimYaw = NewAimYaw;
    }

    FORCEINLINE void SetAimPitch(const float NewAimPitch)
    {
        AimPitch = NewAimPitch;
    }

protected:
    virtual void BeginPlay() override;

    virtual void HandleHealthChanged(AActor* InstigatorASC, AActor* CauserASC, const FGameplayEffectSpec* EffectSpec,
                                     float Magnitude, float OldHealth, float NewHealth);

    virtual void HandleOutOfHealth(AActor* InstigatorASC, AActor* CauserASC, const FGameplayEffectSpec* EffectSpec,
                                   float Magnitude, float OldHealth, float NewHealth);

    virtual void HandleMovementSpeedChanged(AActor* InstigatorASC, AActor* CauserASC,
                                            const FGameplayEffectSpec* EffectSpec,
                                            float Magnitude, float OldMovementSpeed, float NewMovementSpeed);

    void OnMoveSpeedAttributeChanged(const FOnAttributeChangeData& OnAttributeChangeData);

    virtual void OnDeathMontageEnded(UAnimMontage* Montage, bool bInterrupted);

    virtual void HandleItemEquipped(const FGameplayTag& SlotTag, const FInventoryItemInstance& ItemInstance);

    UPROPERTY(EditAnywhere, Category="Character Motion Warping")
    TObjectPtr<UMotionWarpingComponent> MotionWarping;

    UPROPERTY(VisibleAnywhere, Category="Character Move Internal")
    bool bIsTryingToMove = false;

    UPROPERTY(BlueprintReadOnly, Category = "Aim Animation")
    float AimYaw;

    UPROPERTY(BlueprintReadOnly, Category = "Aim Animation")
    float AimPitch;

    UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Character Abilities")
    TObjectPtr<ULLAbilitySystemComponent> AbilitySystemComponent;

    UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Character Inventory")
    TObjectPtr<UInventoryComponent> InventoryComponent;

    UPROPERTY()
    TMap<FGameplayTag, AActor*> EquippedItems;

    UPROPERTY()
    TMap<FGameplayTag, UInventoryItemData*> EquippedItemsData;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character Config")
    TObjectPtr<UCharacterConfigDataAsset> CharacterConfig;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character Indicator")
    TObjectPtr<UStaticMeshComponent> GroundMarkerPlane;

    UPROPERTY(EditDefaultsOnly, Category="Character Indicator")
    TObjectPtr<UCharacterReactionColorData> ReactionColorData;

    UPROPERTY()
    TObjectPtr<UMaterialInstanceDynamic> ReactionColorMaterialID;

    float GetHealthFromAttributeSet() const;

    float GetMaxHealthFromAttributeSet() const;

private:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character Mantle", meta=(AllowPrivateAccess = "true"))
    TObjectPtr<UMantleComponent> MantleComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character Aim", meta=(AllowPrivateAccess = "true"))
    TObjectPtr<UAimSystemComponent> AimSystemComponent;

    FDelegateHandle ReactionFriendlyHandle;
    FDelegateHandle ReactionEnemyHandle;
    FDelegateHandle ReactionNeutralHandle;

    UFUNCTION()
    void OnReactionTagChanged(FGameplayTag ChangedTag, int32 NewCount);
    ECharacterReaction ResolveReactionFromASC() const;
    void ApplyReactionColor(ECharacterReaction CharacterReaction);
};