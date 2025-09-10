// Copyright Pablo Exposito Palomo.


#include "AbilitySystem/AbilityTasks/AT_WaitForTargetClick.h"

#include "DamageSystem/DamageableInterface.h"

UAT_WaitForTargetClick* UAT_WaitForTargetClick::WaitForTargetClick(UGameplayAbility* OwningAbility,
                                                                   TEnumAsByte<ECollisionChannel> InChannel,
                                                                   float InMaxDistance,
                                                                   bool bInIgnoreSelf,
                                                                   bool bInTraceComplex)
{
    UAT_WaitForTargetClick* Task = NewAbilityTask<UAT_WaitForTargetClick>(OwningAbility);
    Task->Channel = InChannel;
    Task->MaxDistance = InMaxDistance;
    Task->bIgnoreSelf = bInIgnoreSelf;
    Task->bTraceComplex = bInTraceComplex;
    Task->bTickingTask = true;

    return Task;
}

void UAT_WaitForTargetClick::Activate()
{
    Super::Activate();

    if (!Ability)
    {
        EndTask();
        return;
    }

    const FGameplayAbilityActorInfo* CurrentActorInfo = Ability->GetCurrentActorInfo();
    if (!CurrentActorInfo)
    {
        EndTask();
        return;
    }

    PlayerController = CurrentActorInfo->PlayerController.Get();
    if (!PlayerController.IsValid())
    {
        EndTask();
    }
}

void UAT_WaitForTargetClick::TickTask(float DeltaTime)
{
    if (!PlayerController.IsValid())
    {
        EndTask();
        return;
    }

    if (!PlayerController->WasInputKeyJustPressed(EKeys::LeftMouseButton))
    {
        return;
    }

    FHitResult Hit;
    if (!PlayerController->GetHitResultUnderCursorByChannel(
        UEngineTypes::ConvertToTraceType(Channel),
        bTraceComplex,
        Hit))
    {
        return;
    }

    // Checks if clicked point is greater than MaxDistance.
    if ((Hit.TraceStart - Hit.ImpactPoint).Size() > MaxDistance)
    {
        return;
    }

    // Checks if implements UDamageableInterface.
    if (const AActor* HitActor = Hit.GetActor())
    {
        if (HitActor->GetClass()->ImplementsInterface(UDamageableInterface::StaticClass()))
        {
            OnClicked.Broadcast(Hit);
        }
    }
}

void UAT_WaitForTargetClick::OnDestroy(bool bInOwnerFinished)
{
    Super::OnDestroy(bInOwnerFinished);
}