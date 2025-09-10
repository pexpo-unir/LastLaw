// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"


/**
 * 
 */
struct LASTLAW_API FLastLawGameplayTags
{
    static const FLastLawGameplayTags& Get()
    {
        return GameplayTags;
    }

    static void InitializeNativeTags();

    // Character

    FGameplayTag Character_Reaction;
    FGameplayTag Character_Reaction_Neutral;
    FGameplayTag Character_Reaction_Friendly;
    FGameplayTag Character_Reaction_Hostile;

    // ITEMS

    FGameplayTag Item;
    FGameplayTag Item_Equipment;
    FGameplayTag Item_Equipment_Head;
    FGameplayTag Item_Projectile;
    FGameplayTag Item_Weapon;
    FGameplayTag Item_Weapon_Gun;
    FGameplayTag Item_Weapon_Rifle;
    FGameplayTag Item_Weapon_Shotgun;

    // COMBAT

    FGameplayTag Combat;
    FGameplayTag Combat_Critical;
    FGameplayTag Combat_Critical_Chance;
    FGameplayTag Combat_Critical_Multiplier;
    FGameplayTag Combat_Damage;
    FGameplayTag Combat_Damage_BaseAmount;

    // DAMAGE (SetByCaller)

    FGameplayTag Damage_Type;
    FGameplayTag Damage_Type_Basic;
    FGameplayTag Damage_Type_Electric;
    FGameplayTag Damage_Type_Fire;
    FGameplayTag Damage_Type_Venom;

    FGameplayTag Damage_Reduction_Duration;
    FGameplayTag Damage_Reduction_Value;

    // STATE

    FGameplayTag State_Aiming;
    FGameplayTag State_Dead;
    FGameplayTag State_Immune_Damage;

    // CUE (GAS)

    FGameplayTag GameplayCue_FloatingDamage;
    FGameplayTag GameplayCue_DeadEye;
    FGameplayTag GameplayCue_Dash;
    FGameplayTag GameplayCue_IronWill;
    FGameplayTag GameplayCue_HitImpact;

    // ABILITIES (GAS)

    FGameplayTag Ability_Aim;
    FGameplayTag Ability_Attack;
    FGameplayTag Ability_Deadeye;
    FGameplayTag Ability_Cooldown;
    FGameplayTag Ability_Dash;
    FGameplayTag Ability_Ironwill;
    FGameplayTag Ability_Cooldown_Attack;
    FGameplayTag Ability_Cooldown_Deadeye;
    FGameplayTag Ability_Cooldown_Dash;
    FGameplayTag Ability_Cooldown_Ironwill;

    // COOLDOWN (SetByCaller)

    FGameplayTag Cooldown_Duration;

    // MESSAGES

    FGameplayTag Message_Ability_Cooldown;

private:
    static FLastLawGameplayTags GameplayTags;
};