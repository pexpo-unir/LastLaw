// Copyright Pablo Exposito Palomo.


#include "AbilitySystem/Attributes/CharacterAttributeSet.h"
#include "GameplayEffectExtension.h"
#include "AbilitySystem/LLAbilitySystemComponent.h"
#include "Perception/AISense_Damage.h"

UCharacterAttributeSet::UCharacterAttributeSet() : Health(10.0f), MaxHealth(10.0f)
{
    bOutOfHealth = false;
    MaxHealthBeforeAttributeChange = 0.0f;
    HealthBeforeAttributeChange = 0.0f;
    MovementSpeedBeforeAttributeChange = 0.0f;
}

bool UCharacterAttributeSet::PreGameplayEffectExecute(FGameplayEffectModCallbackData& Data)
{
    if (!Super::PreGameplayEffectExecute(Data))
    {
        return false;
    }

    HealthBeforeAttributeChange = GetHealth();
    MaxHealthBeforeAttributeChange = GetMaxHealth();

    MovementSpeedBeforeAttributeChange = GetMovementSpeed();

    return true;
}

void UCharacterAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
    Super::PostGameplayEffectExecute(Data);

    // TODO: Immunity? GE is now used to prevent GE damage from being applied.
    constexpr float MinimumHealth = 0.0f;

    const FGameplayEffectContextHandle& EffectContext = Data.EffectSpec.GetEffectContext();
    AActor* Instigator = EffectContext.GetOriginalInstigator();
    AActor* Causer = EffectContext.GetEffectCauser();
    AActor* Target = GetOwningActor();

    if (Data.EvaluatedData.Attribute == GetDamageAttribute())
    {
        const float DamageAmount = FMath::Max(0.f, GetDamage());

        // Convert into -Health and then clamp
        SetHealth(FMath::Clamp(GetHealth() - GetDamage(), MinimumHealth, GetMaxHealth()));
        SetDamage(0.0f);

        if (DamageAmount > 0.f && Target)
        {
            if (UWorld* World = Target->GetWorld())
            {
                if (AActor* PerceptionInstigator = Causer ? Causer : Instigator)
                {
                    UAISense_Damage::ReportDamageEvent(
                        World,
                        Target, // DamagedActor
                        PerceptionInstigator, // Instigator
                        DamageAmount, // Magnitude
                        PerceptionInstigator->GetActorLocation(),
                        Target->GetActorLocation()
                        );
                }
            }
        }
    }
    else if (Data.EvaluatedData.Attribute == GetHealingAttribute())
    {
        // Convert into +Health and then clamp
        SetHealth(FMath::Clamp(GetHealth() + GetHealing(), MinimumHealth, GetMaxHealth()));
        SetHealing(0.0f);
    }
    else if (Data.EvaluatedData.Attribute == GetHealthAttribute())
    {
        SetHealth(FMath::Clamp(GetHealth(), MinimumHealth, GetMaxHealth()));
    }
    else if (Data.EvaluatedData.Attribute == GetMovementSpeedAttribute())
    {
        constexpr float MinimumMovementSpeed = 0.0f;

        const float Clamped = FMath::Clamp(GetMovementSpeed(), MinimumMovementSpeed, GetMaxMovementSpeed());
        if (!FMath::IsNearlyEqual(Clamped, GetMovementSpeed()))
        {
            SetMovementSpeed(Clamped);
        }
    }

    if (GetHealth() != HealthBeforeAttributeChange)
    {
        OnHealthChanged.Broadcast(Instigator, Causer, &Data.EffectSpec, Data.EvaluatedData.Magnitude,
                                  HealthBeforeAttributeChange, GetHealth());
    }

    if (GetHealth() <= 0.0f && !bOutOfHealth)
    {
        OnOutOfHealth.Broadcast(Instigator, Causer, &Data.EffectSpec, Data.EvaluatedData.Magnitude,
                                HealthBeforeAttributeChange, GetHealth());
    }

    // if (GetMovementSpeed() != MovementSpeedBeforeAttributeChange)
    // {
    //     UE_LOG(LogGameplayTags, Log, TEXT("UCharacterAttributeSet::PostGameplayEffectExecute"));
    //     UE_LOG(LogGameplayTags, Log, TEXT("Broadcast(%f)"), GetMovementSpeed());
    //     OnMovementSpeedChanged.Broadcast(Instigator, Causer, &Data.EffectSpec, Data.EvaluatedData.Magnitude,
    //                                      MovementSpeedBeforeAttributeChange, GetMovementSpeed());
    // }

    // Check GetHealth() <= 0.0f again. Broadcast event could change the Health attribute!
    bOutOfHealth = GetHealth() <= 0.0f;
}

void UCharacterAttributeSet::PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const
{
    Super::PreAttributeBaseChange(Attribute, NewValue);

    ClampAttribute(Attribute, NewValue);
}

void UCharacterAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
    Super::PreAttributeChange(Attribute, NewValue);

    ClampAttribute(Attribute, NewValue);
}

void UCharacterAttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
    Super::PostAttributeChange(Attribute, OldValue, NewValue);

    if (Attribute == GetMaxHealthAttribute())
    {
        ULLAbilitySystemComponent* LastLawASC = GetLastLawAbilitySystemComponent();
        check(LastLawASC);

        // Creates GE
        LastLawASC->ApplyModToAttribute(GetHealthAttribute(), EGameplayModOp::Override, NewValue);
    }
}

void UCharacterAttributeSet::ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue) const
{
    if (Attribute == GetHealthAttribute())
    {
        NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHealth());
    }
    else if (Attribute == GetMaxHealthAttribute())
    {
        // Do not allow max health to drop below 1.
        NewValue = FMath::Max(NewValue, 1.0f);
    }
}