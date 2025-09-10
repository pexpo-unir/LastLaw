// Copyright Pablo Exposito Palomo.


#include "AI/Tasks/BTTask_CancelAbility.h"

#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "Character/LLCharacterBase.h"

UBTTask_CancelAbility::UBTTask_CancelAbility()
{
    NodeName = TEXT("Cancel Ability by Tag");
}

EBTNodeResult::Type UBTTask_CancelAbility::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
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

    FGameplayTagContainer TagContainer;
    TagContainer.AddTag(AbilityTag);

    ASC->CancelAbilities(&TagContainer);

    return EBTNodeResult::Succeeded;
}