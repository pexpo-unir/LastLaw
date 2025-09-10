// Copyright Pablo Exposito Palomo.


#include "AbilitySystem/AbilityTasks/AT_AimTick.h"

UAT_AimTick* UAT_AimTick::AimTick(UGameplayAbility* OwningAbility)
{
    UAT_AimTick* Task = NewAbilityTask<UAT_AimTick>(OwningAbility);
    return Task;
}

void UAT_AimTick::Activate()
{
    bTickingTask = true;
}

void UAT_AimTick::TickTask(float DeltaTime)
{
    // Is still active?
    if (ShouldBroadcastAbilityTaskDelegates())
    {
        OnAimTick.Broadcast(DeltaTime);
    }
}

void UAT_AimTick::OnDestroy(bool AbilityEnded)
{
    bTickingTask = false;
    Super::OnDestroy(AbilityEnded);
}