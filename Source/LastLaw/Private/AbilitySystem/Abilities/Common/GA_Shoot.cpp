// Copyright Pablo Exposito Palomo.


#include "AbilitySystem/Abilities/Common/GA_Shoot.h"

#include "Inventory/InventoryComponent.h"

UGA_Shoot::UGA_Shoot()
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

    ActivationRequiredTags.AddTag(FLastLawGameplayTags::Get().State_Aiming);
}

bool UGA_Shoot::CheckCost(const FGameplayAbilitySpecHandle Handle,
                          const FGameplayAbilityActorInfo* ActorInfo,
                          FGameplayTagContainer* OptionalRelevantTags) const
{
    if (const ALLCharacterBase* Character = GetLLCharacter())
    {
        if (const UInventoryComponent* Inventory = Character->GetInventoryComponent())
        {
            const int32 CurrentQuantity = Inventory->GetEquippedItems()[ProjectileSlot].Quantity;
            return CurrentQuantity >= ProjectileCost;
        }
    }

    return false;
}

void UGA_Shoot::ApplyCost(const FGameplayAbilitySpecHandle Handle,
                          const FGameplayAbilityActorInfo* ActorInfo,
                          const FGameplayAbilityActivationInfo ActivationInfo) const
{
    if (const ALLCharacterBase* Character = GetLLCharacter())
    {
        if (UInventoryComponent* Inventory = Character->GetInventoryComponent())
        {
            Inventory->ConsumeEquippedItem(ProjectileSlot, ProjectileCost);
        }
    }
}

void UGA_Shoot::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                const FGameplayAbilityActorInfo* ActorInfo,
                                const FGameplayAbilityActivationInfo ActivationInfo,
                                const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    const ALLCharacterBase* Character = GetLLCharacter();
    if (!Character)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
        return;
    }

    TSubclassOf<AActor> ProjectileClass = nullptr;

    if (const UInventoryComponent* Inventory = Character->GetInventoryComponent())
    {
        ProjectileClass = Inventory->GetEquippedItems()[ProjectileSlot].ItemData->ItemActorClass;
    }

    // Check cost and cooldown.
    if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
    {
        UE_LOG(LogTemp, Error, TEXT("UGA_Shoot Ability could not be activated"));
        EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
        return;
    }

    // Llamada a Blueprint
    OnShoot(ProjectileClass.GetDefaultObject());

    EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
}