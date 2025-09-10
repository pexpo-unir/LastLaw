// Copyright Pablo Exposito Palomo.


#include "Weapon/WeaponBase.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "AbilitySystem/AbilityInputID.h"
#include "AimSystem/AimData.h"
#include "AimSystem/AimSystemComponent.h"
#include "Character/LLCharacterBase.h"
#include "Combat/WeaponProjectileParams.h"
#include "Components/ArrowComponent.h"
#include "DamageSystem/DamageableInterface.h"
#include "Perception/AISense_Hearing.h"
#include "Projectile/LLProjectileInstant.h"

AWeaponBase::AWeaponBase()
{
    PrimaryActorTick.bCanEverTick = false;

    WeaponMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
    WeaponMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    RootComponent = WeaponMeshComponent;

    MuzzleArrowComponent = CreateDefaultSubobject<UArrowComponent>(TEXT("MuzzleArrow"));
    MuzzleArrowComponent->ArrowColor = FColor(255, 0, 255);
    MuzzleArrowComponent->bTreatAsASprite = true;
    MuzzleArrowComponent->SetupAttachment(WeaponMeshComponent);
    MuzzleArrowComponent->bIsScreenSizeScaled = true;
    MuzzleArrowComponent->SetSimulatePhysics(false);

    MuzzleFlashComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("MuzzleFlash"));
    MuzzleFlashComponent->SetAutoActivate(false);
    MuzzleFlashComponent->SetupAttachment(MuzzleArrowComponent);
}

void AWeaponBase::Use(const TSubclassOf<ALLProjectileBase> Projectile)
{
    ALLProjectileBase* SpawnedProjectile = GetWorld()->SpawnActor<ALLProjectileBase>(Projectile,
        MuzzleArrowComponent->GetComponentLocation(),
        MuzzleArrowComponent->GetComponentRotation());

    MuzzleFlashComponent->SetAsset(SpawnedProjectile->GetMuzzleEffectOverride(), false);
    MuzzleFlashComponent->Activate();

    switch (FireMode)
    {
        case EWeaponFireMode::Hitscan: {
            if (ALLProjectileInstant* ProjectileInstant = Cast<ALLProjectileInstant>(SpawnedProjectile))
            {
                const FAimData Data = OwnerCharacter->GetAimSystemComponent()->GetAimData();
                PerformHitscan(ProjectileInstant, Data);
            }
            break;
        }
        case EWeaponFireMode::Bullet:
            // SpawnProjectile();
            break;
    }
}

// TODO: Knifes?
void AWeaponBase::PerformHitscan(ALLProjectileInstant* ProjectileInstant, FAimData AimData) const
{
    if (!OwnerCharacter) return;

    FVector TraceStart = AimData.StartPoint;
    FVector TraceEnd = AimData.EndPoint;

    FCollisionQueryParams CollisionQueryParams;
    CollisionQueryParams.AddIgnoredActor(this);
    CollisionQueryParams.AddIgnoredActor(OwnerCharacter);

    if (FHitResult Hit; GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd,
                                                             TraceChannel, CollisionQueryParams))
    {
        ProjectileInstant->SetHitLocation(Hit.ImpactPoint);

        AActor* HitActor = Hit.GetActor();
        if (!HitActor)
        {
            return;
        }

        UAISense_Hearing::ReportNoiseEvent(GetWorld(), Hit.Location, 1.0f, OwnerCharacter, 500.0f);

        if (HitActor->GetClass()->ImplementsInterface(UDamageableInterface::StaticClass()))
        {
            if (UAbilitySystemComponent* AbilitySystemTarget =
                UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(HitActor))
            {
                FWeaponProjectileParams WeaponProjectileParams;
                WeaponProjectileParams.AbilitySystemSource = OwnerCharacter->GetAbilitySystemComponent();
                WeaponProjectileParams.AbilitySystemTarget = AbilitySystemTarget;
                WeaponProjectileParams.DamageAmount = DamageBase;
                WeaponProjectileParams.CriticalChance = CriticalChance;
                WeaponProjectileParams.CriticalMultiplier = CriticalMultiplier;

                ProjectileInstant->ApplyGameplayEffect(WeaponProjectileParams);
            }
            else
            {
                IDamageableInterface::Execute_ReceiveDamage(HitActor, DamageBase, OwnerCharacter, ProjectileInstant);
            }
        }
    }
    else
    {
        ProjectileInstant->SetHitLocation(TraceEnd);
    }
}

bool AWeaponBase::RequiresAiming() const
{
    return bRequiresAiming;
}

UStaticMeshComponent* AWeaponBase::GetWeaponMeshComponent() const
{
    return WeaponMeshComponent;
}

void AWeaponBase::EquipToCharacter_Implementation(ALLCharacterBase* Character, const FGameplayTag& SlotTag)
{
    OwnerCharacter = Character;
    if (!OwnerCharacter)
    {
        UE_LOG(LogLevel, Warning, TEXT("Trying to equip a weapon on a nullptr character."));
        return;
    }

    UAbilitySystemComponent* OwnerASC = OwnerCharacter->GetAbilitySystemComponent();
    if (!OwnerASC)
    {
        return;
    }

    const FName SocketName = FName("hand_r_item_socket");
    AttachToComponent(OwnerCharacter->GetMesh(),
                      FAttachmentTransformRules::SnapToTargetNotIncludingScale, SocketName);

    TArray<TSubclassOf<UGameplayAbility>> Abilities;
    Execute_GetGrantedAbilities(this, Abilities);

    for (const TSubclassOf<UGameplayAbility>& AbilityClass : Abilities)
    {
        if (AbilityClass)
        {
            FGameplayAbilitySpec Spec(AbilityClass, 1, static_cast<int32>(EAbilityInputID::Shoot));

            const FGameplayAbilitySpecHandle Handle = OwnerASC->GiveAbility(Spec);
            GrantedAbilityHandles.Add(Handle);
        }
    }
}

void AWeaponBase::UnequipFromCharacter_Implementation()
{
    UAbilitySystemComponent* OwnerASC = OwnerCharacter->GetAbilitySystemComponent();
    if (!OwnerASC)
    {
        return;
    }

    for (const FGameplayAbilitySpecHandle& GrantedAbility : GrantedAbilityHandles)
    {
        if (GrantedAbility.IsValid())
        {
            OwnerASC->ClearAbility(GrantedAbility);
        }
    }

    GrantedAbilityHandles.Empty();

    OwnerCharacter = nullptr;
}

void AWeaponBase::SetCustomDepth_Implementation(bool bEnabled, int32 StencilValue)
{
    IEquippableItemInterface::SetCustomDepth_Implementation(bEnabled, StencilValue);

    WeaponMeshComponent->SetRenderCustomDepth(bEnabled);
    WeaponMeshComponent->SetCustomDepthStencilValue(StencilValue);
}

void AWeaponBase::GetGrantedAbilities_Implementation(TArray<TSubclassOf<UGameplayAbility>>& OutAbilities) const
{
    if (ShootAbility)
    {
        OutAbilities.Add(ShootAbility);
    }
}

inline void AWeaponBase::BeginPlay()
{
    Super::BeginPlay();

    if (MuzzleFlashEffect)
    {
        MuzzleFlashComponent->SetAsset(MuzzleFlashEffect, false);
    }
}