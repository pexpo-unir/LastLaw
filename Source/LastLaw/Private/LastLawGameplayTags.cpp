// Copyright Pablo Exposito Palomo.


#include "LastLawGameplayTags.h"
#include "GameplayTagsManager.h"

FLastLawGameplayTags FLastLawGameplayTags::GameplayTags;

void FLastLawGameplayTags::InitializeNativeTags()
{
    UGameplayTagsManager& GameplayTagsManager = UGameplayTagsManager::Get();

    // Character

    GameplayTags.Character_Reaction = GameplayTagsManager.AddNativeGameplayTag(
        FName("Character.Reaction"),
        TEXT("Character Reaction Behavior.")
        );

    GameplayTags.Character_Reaction_Neutral = GameplayTagsManager.AddNativeGameplayTag(
        FName("Character.Reaction.Neutral"),
        TEXT("Character Reaction Behavior.")
        );

    GameplayTags.Character_Reaction_Friendly = GameplayTagsManager.AddNativeGameplayTag(
        FName("Character.Reaction.Friendly"),
        TEXT("Character Reaction Behavior.")
        );

    GameplayTags.Character_Reaction_Hostile = GameplayTagsManager.AddNativeGameplayTag(
        FName("Character.Reaction.Hostile"),
        TEXT("Character Reaction Behavior.")
        );

    // ITEMS

    GameplayTags.Item = GameplayTagsManager.AddNativeGameplayTag(
        FName("Item"),
        TEXT("General tag for any item.")
        );

    GameplayTags.Item_Equipment = GameplayTagsManager.AddNativeGameplayTag(
        FName("Item.Equipment"),
        TEXT("Equipment-type item.")
        );

    GameplayTags.Item_Equipment_Head = GameplayTagsManager.AddNativeGameplayTag(
        FName("Item.Equipment.Head"),
        TEXT("Equipment for the head slot.")
        );

    GameplayTags.Item_Projectile = GameplayTagsManager.AddNativeGameplayTag(
        FName("Item.Projectile"),
        TEXT("Projectile-type item.")
        );

    GameplayTags.Item_Weapon = GameplayTagsManager.AddNativeGameplayTag(
        FName("Item.Weapon"),
        TEXT("Weapon-type item.")
        );

    GameplayTags.Item_Weapon_Gun = GameplayTagsManager.AddNativeGameplayTag(
        FName("Item.Weapon.Gun"),
        TEXT("Gun weapon.")
        );

    GameplayTags.Item_Weapon_Rifle = GameplayTagsManager.AddNativeGameplayTag(
        FName("Item.Weapon.Rifle"),
        TEXT("Rifle weapon.")
        );

    GameplayTags.Item_Weapon_Shotgun = GameplayTagsManager.AddNativeGameplayTag(
        FName("Item.Weapon.Shotgun"),
        TEXT("Shotgun weapon.")
        );

    // COMBAT

    GameplayTags.Combat = GameplayTagsManager.AddNativeGameplayTag(
        FName("Combat"),
        TEXT("Root tag for combat-related mechanics. Useful in executions.")
        );

    GameplayTags.Combat_Critical = GameplayTagsManager.AddNativeGameplayTag(
        FName("Combat.Critical"),
        TEXT("Tag related to any critical event.")
        );

    GameplayTags.Combat_Critical_Chance = GameplayTagsManager.AddNativeGameplayTag(
        FName("Combat.Critical.Chance"),
        TEXT("SetByCaller tag for chance of performing a critical hit.")
        );

    GameplayTags.Combat_Critical_Multiplier = GameplayTagsManager.AddNativeGameplayTag(
        FName("Combat.Critical.Multiplier"),
        TEXT("SetByCaller tag for multiplier applied to damage base.")
        );

    GameplayTags.Combat_Damage = GameplayTagsManager.AddNativeGameplayTag(
        FName("Combat.Damage"),
        TEXT("Tag related to any damage event.")
        );

    GameplayTags.Combat_Damage_BaseAmount = GameplayTagsManager.AddNativeGameplayTag(
        FName("Combat.Damage.BaseAmount"),
        TEXT("SetByCaller tag for base damage before modifiers.")
        );

    // DAMAGE (SetByCaller)

    GameplayTags.Damage_Type = GameplayTagsManager.AddNativeGameplayTag(
        FName("Damage.Type"),
        TEXT("Category for specifying type of damage.")
        );

    GameplayTags.Damage_Type_Basic = GameplayTagsManager.AddNativeGameplayTag(
        FName("Damage.Type.Basic"),
        TEXT("Basic or physical damage.")
        );

    GameplayTags.Damage_Type_Electric = GameplayTagsManager.AddNativeGameplayTag(
        FName("Damage.Type.Electric"),
        TEXT("Electric damage.")
        );

    GameplayTags.Damage_Type_Fire = GameplayTagsManager.AddNativeGameplayTag(
        FName("Damage.Type.Fire"),
        TEXT("Fire damage.")
        );

    GameplayTags.Damage_Type_Venom = GameplayTagsManager.AddNativeGameplayTag(
        FName("Damage.Type.Venom"),
        TEXT("Poison or venom damage.")
        );

    GameplayTags.Damage_Reduction_Duration = GameplayTagsManager.AddNativeGameplayTag(
        FName("Damage.Reduction.Duration"),
        TEXT("Damage reduction duration.")
        );

    GameplayTags.Damage_Reduction_Value = GameplayTagsManager.AddNativeGameplayTag(
        FName("Damage.Reduction.Value"),
        TEXT("Damage reduction value.")
        );

    // STATE

    GameplayTags.State_Aiming = GameplayTagsManager.AddNativeGameplayTag(
        FName("State.Aiming"),
        TEXT("Aiming character state.")
        );

    GameplayTags.State_Dead = GameplayTagsManager.AddNativeGameplayTag(
        FName("State.Dead"),
        TEXT("Dead character state.")
        );

    GameplayTags.State_Immune_Damage = GameplayTagsManager.AddNativeGameplayTag(
        FName("State.Immune.Damage"),
        TEXT("Immune to damage character state.")
        );

    // CUE (GAS)

    GameplayTags.GameplayCue_FloatingDamage = GameplayTagsManager.AddNativeGameplayTag(
        FName("GameplayCue.FloatingDamage"),
        TEXT("FloatingDamage CUE bind.")
        );

    GameplayTags.GameplayCue_DeadEye = GameplayTagsManager.AddNativeGameplayTag(
        FName("GameplayCue.DeadEye"),
        TEXT("DeadEye CUE bind.")
        );

    GameplayTags.GameplayCue_Dash = GameplayTagsManager.AddNativeGameplayTag(
        FName("GameplayCue.Dash"),
        TEXT("Dash CUE bind.")
        );

    GameplayTags.GameplayCue_IronWill = GameplayTagsManager.AddNativeGameplayTag(
        FName("GameplayCue.IronWill"),
        TEXT("IronWill CUE bind.")
        );

    GameplayTags.GameplayCue_HitImpact = GameplayTagsManager.AddNativeGameplayTag(
        FName("GameplayCue.HitImpact"),
        TEXT("HitImpact CUE bind.")
        );

    // ABILITIES (GAS)

    GameplayTags.Ability_Aim = GameplayTagsManager.AddNativeGameplayTag(
        FName("Ability.Aim"),
        TEXT("Ability.")
        );

    GameplayTags.Ability_Attack = GameplayTagsManager.AddNativeGameplayTag(
        FName("Ability.Attack"),
        TEXT("Ability.")
        );

    GameplayTags.Ability_Deadeye = GameplayTagsManager.AddNativeGameplayTag(
        FName("Ability.Deadeye"),
        TEXT("Ability.")
        );

    GameplayTags.Ability_Dash = GameplayTagsManager.AddNativeGameplayTag(
        FName("Ability.Dash"),
        TEXT("Ability.")
        );

    GameplayTags.Ability_Ironwill = GameplayTagsManager.AddNativeGameplayTag(
        FName("Ability.Ironwill"),
        TEXT("Ability.")
        );

    GameplayTags.Ability_Cooldown = GameplayTagsManager.AddNativeGameplayTag(
        FName("Ability.Cooldown"),
        TEXT("Ability Cooldown.")
        );

    GameplayTags.Ability_Cooldown_Attack = GameplayTagsManager.AddNativeGameplayTag(
        FName("Ability.Cooldown.Attack"),
        TEXT("Ability Cooldown.")
        );

    GameplayTags.Ability_Cooldown_Deadeye = GameplayTagsManager.AddNativeGameplayTag(
        FName("Ability.Cooldown.Deadeye"),
        TEXT("Ability Cooldown.")
        );

    GameplayTags.Ability_Cooldown_Dash = GameplayTagsManager.AddNativeGameplayTag(
        FName("Ability.Cooldown.Dash"),
        TEXT("Ability Cooldown.")
        );

    GameplayTags.Ability_Cooldown_Ironwill = GameplayTagsManager.AddNativeGameplayTag(
        FName("Ability.Cooldown.Ironwill"),
        TEXT("Ability Cooldown.")
        );

    // COOLDOWN (SetByCaller)

    GameplayTags.Cooldown_Duration = GameplayTagsManager.AddNativeGameplayTag(
        FName("Cooldown.Duration"),
        TEXT("Cooldown Duration.")
        );

    // MESSAGES

    GameplayTags.Message_Ability_Cooldown = GameplayTagsManager.AddNativeGameplayTag(
        FName("Message.Ability.Cooldown"),
        TEXT("Message to indicate that a ability has started its cooldown.")
        );
}