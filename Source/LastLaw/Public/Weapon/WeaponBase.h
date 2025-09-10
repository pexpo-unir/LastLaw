// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "AbilitySystem/GrantsAbilitiesInterface.h"
#include "AimSystem/AimData.h"
#include "Inventory/EquippableItemInterface.h"

#include "WeaponBase.generated.h"

struct FGameplayAbilitySpecHandle;
class ALLCharacterBase;
class ALLProjectileInstant;
class ALLProjectileBase;
struct FAimData;
class UArrowComponent;

UENUM(BlueprintType)
enum class EWeaponFireMode : uint8
{
    Hitscan UMETA(DisplayName = "Hitscan"),
    Bullet UMETA(DisplayName = "Bullet")
};

UCLASS(Abstract)
class LASTLAW_API AWeaponBase : public AActor, public IEquippableItemInterface, public IGrantsAbilitiesInterface
{
    GENERATED_BODY()

public:
    AWeaponBase();

    UFUNCTION(BlueprintCallable)
    virtual void Use(const TSubclassOf<ALLProjectileBase> Projectile);

    void PerformHitscan(ALLProjectileInstant* ProjectileInstant, FAimData AimData) const;

    UFUNCTION(BlueprintCallable)
    bool RequiresAiming() const;

    UFUNCTION(BlueprintCallable)
    UStaticMeshComponent* GetWeaponMeshComponent() const;

    // IEquippableItemInterface
    virtual void EquipToCharacter_Implementation(ALLCharacterBase* Character, const FGameplayTag& SlotTag) override;
    virtual void UnequipFromCharacter_Implementation() override;
    virtual void SetCustomDepth_Implementation(bool bEnabled, int32 StencilValue) override;
    // ~ IEquippableItemInterface

    // IGrantsAbilitiesInterface
    virtual void GetGrantedAbilities_Implementation(TArray<TSubclassOf<UGameplayAbility>>& OutAbilities) const override;
    // ~ IGrantsAbilitiesInterface

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, Category = "GAS")
    TSubclassOf<UGameplayAbility> ShootAbility;

    UPROPERTY(EditDefaultsOnly, Category = "Weapon Base")
    TObjectPtr<UStaticMeshComponent> WeaponMeshComponent;

    UPROPERTY(EditDefaultsOnly, Category = "Weapon Base")
    TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Pawn;

    UPROPERTY(EditDefaultsOnly, Category = "Weapon Base | Stats")
    float DamageBase = 1.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Weapon Base | Stats",
        meta=(ClampMin = "0.0", ClampMax = "100.0", UIMin = "0.0", UIMax = "100.0", Units = "Percent"))
    float CriticalChance = 0.10f;

    UPROPERTY(EditDefaultsOnly, Category = "Weapon Base | Stats")
    float CriticalMultiplier = 2.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Weapon Base | Stats")
    float Cooldown = 0.333f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Base")
    EWeaponFireMode FireMode = EWeaponFireMode::Hitscan;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Base")
    bool bRequiresAiming = true;

    UPROPERTY()
    TObjectPtr<ALLCharacterBase> OwnerCharacter;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base | VFX")
    TObjectPtr<UNiagaraComponent> MuzzleFlashComponent;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon Base | VFX")
    TObjectPtr<UNiagaraSystem> MuzzleFlashEffect;

private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UArrowComponent> MuzzleArrowComponent;

    UPROPERTY()
    TArray<FGameplayAbilitySpecHandle> GrantedAbilityHandles;
};