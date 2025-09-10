// Copyright Pablo Exposito Palomo.


#include "AbilitySystem/Abilities/Common/GA_Aim.h"

#include "LastLawGameplayTags.h"
#include "AbilitySystem/AbilityTasks/AT_AimTick.h"
#include "Abilities/Tasks/AbilityTask_WaitInputRelease.h"
#include "AbilitySystem/Attributes/CharacterAttributeSet.h"
#include "AimSystem/AimSystemComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

UGA_Aim::UGA_Aim()
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

    ActivationOwnedTags.AddTag(FLastLawGameplayTags::Get().State_Aiming);
}

void UGA_Aim::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                              const FGameplayAbilityActorInfo* ActorInfo,
                              const FGameplayAbilityActivationInfo ActivationInfo,
                              const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    // Aim logic
    if (ALLCharacterBase* Character = GetLLCharacter())
    {
        Character->GetCharacterMovement()->bOrientRotationToMovement = false;

        if (Character->GetAimSystemComponent())
        {
            Character->GetAimSystemComponent()->StartAim();
        }

        // Apply effect
        if (MovementSpeedEffect)
        {
            const UGameplayEffect* Effect = MovementSpeedEffect->GetDefaultObject<UGameplayEffect>();
            MovementEffectHandle = ApplyGameplayEffectToOwner(Handle, ActorInfo, ActivationInfo, Effect, 1.0f);

            // MovementSpeedEffect is Infinite + Multiply, so its does not call callbacks
            //Character->GetCharacterMovement()->MaxWalkSpeed = Character->CharacterAttributes->GetMovementSpeed();
        }

        // Tasks
        AimTask = UAT_AimTick::AimTick(this);
        AimTask->OnAimTick.AddDynamic(this, &UGA_Aim::OnAimTick);
        AimTask->ReadyForActivation();

        // Actor is player controlled. Waiting for player Input.
        // AI is driven via BT.
        if (ActorInfo->IsLocallyControlledPlayer())
        {
            UE_LOG(LogLLGameplayAbility, Log, TEXT("ActorInfo IsLocallyControlledPlayer. Create WaitReleaseTask."));
            UAbilityTask_WaitInputRelease* WaitReleaseTask =
                UAbilityTask_WaitInputRelease::WaitInputRelease(this, true);
            WaitReleaseTask->OnRelease.AddDynamic(this, &UGA_Aim::OnInputReleased);
            WaitReleaseTask->ReadyForActivation();
        }
    }
}

void UGA_Aim::CancelAbility(const FGameplayAbilitySpecHandle Handle,
                            const FGameplayAbilityActorInfo* ActorInfo,
                            const FGameplayAbilityActivationInfo ActivationInfo,
                            bool bReplicateCancelAbility)
{
    Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}

void UGA_Aim::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                         const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility,
                         bool bWasCancelled)
{
    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

    if (ALLCharacterBase* Character = GetLLCharacter())
    {
        Character->GetCharacterMovement()->bOrientRotationToMovement = true;

        if (Character->GetAimSystemComponent())
        {
            Character->GetAimSystemComponent()->StopAim();
        }

        if (MovementEffectHandle.IsValid())
        {
            ActorInfo->AbilitySystemComponent->RemoveActiveGameplayEffect(MovementEffectHandle);
            //Character->GetCharacterMovement()->MaxWalkSpeed = Character->CharacterAttributes->GetMovementSpeed();
        }
    }

    if (AimTask)
    {
        AimTask->EndTask();
        AimTask = nullptr;
    }
}

void UGA_Aim::OnAimTick(float DeltaTime)
{
    if (ALLCharacterBase* Character = GetLLCharacter())
    {
        const FName SocketName = FName("hand_r_item_socket");
        const FVector ActorLocation = Character->GetMesh()->GetSocketLocation(SocketName);
        const FVector MouseCursorLocation = Character->GetAimingLocation();
        const FVector AimDirection = MouseCursorLocation - ActorLocation;

        Character->GetAimSystemComponent()->UpdateAim(ActorLocation, MouseCursorLocation, Character->AimDistance);

        const FRotator ActorRotation = Character->GetActorRotation();
        const FRotator LookAtRotation = AimDirection.Rotation();

        const float DeltaYaw = FMath::FindDeltaAngleDegrees(ActorRotation.Yaw, LookAtRotation.Yaw);
        const float DeltaPitch = FMath::FindDeltaAngleDegrees(ActorRotation.Pitch, LookAtRotation.Pitch);

        // For animation: AimOffset
        Character->SetAimYaw(DeltaYaw);
        Character->SetAimPitch(DeltaPitch);

        if (!AimDirection.IsNearlyZero())
        {
            FRotator TargetRotation = AimDirection.Rotation();
            TargetRotation.Pitch = 0;
            TargetRotation.Roll = 0;

            // TODO: Magic number.
            const FRotator SmoothRot = FMath::RInterpTo(ActorRotation, TargetRotation, DeltaTime, 15.0f);
            Character->SetActorRotation(SmoothRot);
        }
    }
}

void UGA_Aim::OnInputReleased(float TimeHeld)
{
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UGA_Aim::OnWaitDelayFinished()
{
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}