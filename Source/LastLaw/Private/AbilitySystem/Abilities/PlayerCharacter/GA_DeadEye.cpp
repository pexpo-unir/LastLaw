// Copyright Pablo Exposito Palomo.


#include "AbilitySystem/Abilities/PlayerCharacter/GA_DeadEye.h"

#include "LastLawGameplayTags.h"
#include "AbilitySystem/AbilityTasks/AT_WaitForTargetClick.h"
#include "Combat/WeaponProjectileParams.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "Projectile/LLProjectileInstant.h"
#include "UI/HUD/AbilitySlotViewModel.h"

UGA_DeadEye::UGA_DeadEye(): CurrentGlobalTimeDilation(1)
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerExecution;
}

void UGA_DeadEye::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                  const FGameplayAbilityActivationInfo ActivationInfo,
                                  const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    // Check cost and cooldown.
    if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
    {
        UE_LOG(LogTemp, Error, TEXT("UGA_DeadEye Ability could not be activated"));
        EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
        return;
    }

    if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
    {
        if (DeadEyeStateEffect)
        {
            FGameplayEffectContextHandle Ctx = ASC->MakeEffectContext();
            Ctx.AddSourceObject(this);

            FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(DeadEyeStateEffect, GetAbilityLevel(), Ctx);
            if (SpecHandle.IsValid())
            {
                DeadEyeAGEHandle = ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
            }
        }
    }

    UGameplayMessageSubsystem& MessageSubsystem = UGameplayMessageSubsystem::Get(this);

    const FGameplayTag ChannelTag = FLastLawGameplayTags::Get().Message_Ability_Cooldown;
    FAbilityCooldownMessage OutgoingMessage;
    OutgoingMessage.Slot = EAbilityInputID::AbilitySlot1; // TODO: Get slot.
    OutgoingMessage.Duration = GetCooldownDuration();
    OutgoingMessage.TimeRemaining = GetCooldownDuration();

    MessageSubsystem.BroadcastMessage(ChannelTag, OutgoingMessage);

    MarkedTargets.Empty();
    DeadEyeCrosshairWidgetComponents.Empty();

    // Start end ability timer.
    GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &UGA_DeadEye::OnTimerExpired,
                                           TargetingDuration * AbilityGlobalTimeDilation, false);
    UE_LOG(LogGameplayTags, Log, TEXT("TargetingDuration * AbilityGlobalTimeDilation= %f"),
           TargetingDuration * AbilityGlobalTimeDilation);

    CurrentGlobalTimeDilation = GetWorld()->GetWorldSettings()->GetEffectiveTimeDilation();
    GetWorld()->GetWorldSettings()->SetTimeDilation(AbilityGlobalTimeDilation);

    ClickTask = UAT_WaitForTargetClick::WaitForTargetClick(this, ECC_Pawn, /*MaxDist*/ 50000.f, /*IgnoreSelf*/ true);
    if (ClickTask)
    {
        ClickTask->OnClicked.AddDynamic(this, &UGA_DeadEye::HandleClick);
        ClickTask->ReadyForActivation();
    }

    // TODO: Widget, postprocess, etc.
}

void UGA_DeadEye::CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility)
{
    Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}

void UGA_DeadEye::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                             const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility,
                             bool bWasCancelled)
{
    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

    GetWorld()->GetTimerManager().ClearTimer(TimerHandle);

    GetWorld()->GetWorldSettings()->SetTimeDilation(CurrentGlobalTimeDilation);

    if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
    {
        if (DeadEyeAGEHandle.IsValid())
        {
            UE_LOG(LogGameplayTags, Log, TEXT("UGA_DeadEye::EndAbility"));
            ASC->RemoveActiveGameplayEffect(DeadEyeAGEHandle);
            DeadEyeAGEHandle.Invalidate();
        }
    }
}

void UGA_DeadEye::OnTargetMarked(AActor* TargetActor)
{
    if (!TargetActor || MarkedTargets.Contains(TargetActor))
    {
        return;
    }

    if (MarkedTargets.Num() >= MaxTargets)
    {
        return; // Fail Safe
    }

    MarkedTargets.Add(TargetActor);

    SetMarker(TargetActor);

    if (MarkedTargets.Num() >= MaxTargets)
    {
        GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &UGA_DeadEye::OnTimerExpired,
                                               0.5f * AbilityGlobalTimeDilation, false);
    }
}

void UGA_DeadEye::OnTimerExpired()
{
    //GetWorld()->GetTimerManager().ClearTimer(TimerHandle); // Ensure the timer is no longer running.

    for (const TWeakObjectPtr<AActor>& WeakTarget : MarkedTargets)
    {
        if (const AActor* Target = WeakTarget.Get())
        {
            PerformHitscan(GetAvatarActorFromActorInfo()->GetActorLocation(), Target->GetActorLocation());
        }
    }

    for (TWeakObjectPtr<UWidgetComponent>& WeakWidgetComponent : DeadEyeCrosshairWidgetComponents)
    {
        if (UWidgetComponent* WidgetComponent = WeakWidgetComponent.Get())
        {
            WidgetComponent->DestroyComponent();
        }
    }

    MarkedTargets.Empty();
    DeadEyeCrosshairWidgetComponents.Empty();

    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UGA_DeadEye::HandleClick(const FHitResult& Hit)
{
    if (!Hit.bBlockingHit)
    {
        return;
    }

    AActor* Target = Hit.GetActor();
    if (!Target)
    {
        return;
    }

    OnTargetMarked(Target);
}

void UGA_DeadEye::PerformHitscan(const FVector& TraceStart, const FVector& TraceEnd) const
{
    FCollisionQueryParams CollisionQueryParams;
    CollisionQueryParams.AddIgnoredActor(GetAvatarActorFromActorInfo());

    ALLProjectileInstant* ProjectileInstant = GetWorld()->SpawnActor<ALLProjectileInstant>(
        ProjectileInstantClass,
        TraceStart, FRotator::ZeroRotator
        );

    if (FHitResult Hit; GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd,
                                                             ECC_Pawn, CollisionQueryParams))
    {
        ProjectileInstant->SetHitLocation(Hit.ImpactPoint);

        AActor* HitActor = Hit.GetActor();
        if (!HitActor)
        {
            return;
        }

        if (IDamageableInterface* DamageableActor = Cast<IDamageableInterface>(HitActor))
        {
            if (UAbilitySystemComponent* AbilitySystemTarget = DamageableActor->GetAbilitySystemComponent())
            {
                FWeaponProjectileParams WeaponProjectileParams;
                WeaponProjectileParams.AbilitySystemSource = GetAbilitySystemComponentFromActorInfo();
                WeaponProjectileParams.AbilitySystemTarget = AbilitySystemTarget;
                WeaponProjectileParams.DamageAmount = DamageBase;
                WeaponProjectileParams.CriticalChance = CriticalChance;
                WeaponProjectileParams.CriticalMultiplier = CriticalMultiplier;

                ProjectileInstant->ApplyGameplayEffect(WeaponProjectileParams);
            }
        }
    }
    else
    {
        ProjectileInstant->SetHitLocation(TraceEnd);
    }
}

void UGA_DeadEye::SetMarker(AActor* TargetActor)
{
    if (DeadEyeCrosshairWidgetBlueprint)
    {
        if (UWidgetComponent* CrosshairWidgetComp = NewObject<UWidgetComponent>(TargetActor))
        {
            CrosshairWidgetComp->RegisterComponent();

            CrosshairWidgetComp->AttachToComponent(TargetActor->GetRootComponent(),
                                                   FAttachmentTransformRules::KeepRelativeTransform);

            CrosshairWidgetComp->SetWidgetClass(DeadEyeCrosshairWidgetBlueprint);
            CrosshairWidgetComp->SetWidgetSpace(EWidgetSpace::Screen);
            CrosshairWidgetComp->SetDrawSize(FVector2D(256, 256));
            CrosshairWidgetComp->SetDrawAtDesiredSize(true);
            CrosshairWidgetComp->SetCastShadow(false);
            CrosshairWidgetComp->SetPivot(FVector2D(0.5f, 0.5f));

            CrosshairWidgetComp->SetRelativeLocation(FVector(0.f, 0.f, 0.f));

            DeadEyeCrosshairWidgetComponents.Add(CrosshairWidgetComp);
        }
    }
}