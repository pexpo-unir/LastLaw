// Copyright Pablo Exposito Palomo.


#include "AI/Tasks/BTTask_ActivateAbility.h"

#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "Character/LLCharacterBase.h"

UBTTask_ActivateAbility::UBTTask_ActivateAbility()
{
    NodeName = TEXT("Activate Ability by Tag");
}

EBTNodeResult::Type UBTTask_ActivateAbility::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    const AAIController* AIController = OwnerComp.GetAIOwner();
    if (!AIController)
    {
        return EBTNodeResult::Failed;
    }

    const ALLCharacterBase* Character = Cast<ALLCharacterBase>(AIController->GetPawn());
    if (!Character)
    {
        return EBTNodeResult::Failed;
    }

    UAbilitySystemComponent* ASC = Character->GetAbilitySystemComponent();
    if (!ASC)
    {
        return EBTNodeResult::Failed;
    }

    if (!AbilityTag.IsValid())
    {
        return EBTNodeResult::Failed;
    }

    if (const FGameplayTagContainer TagContainer(AbilityTag); !ASC->TryActivateAbilitiesByTag(TagContainer))
    {
        return EBTNodeResult::Failed;
    }

    return EBTNodeResult::Succeeded;
}