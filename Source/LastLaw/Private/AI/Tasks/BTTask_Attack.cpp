// Copyright Pablo Exposito Palomo.


#include "AI/Tasks/BTTask_Attack.h"

#include "AIController.h"
#include "Character/CharacterControlInterface.h"

UBTTask_Attack::UBTTask_Attack()
{
    NodeName = TEXT("Attack");
}

EBTNodeResult::Type UBTTask_Attack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    if (const AAIController* AIController = OwnerComp.GetAIOwner())
    {
        if (APawn* AIPawn = AIController->GetPawn())
        {
            if (ICharacterControlInterface* ControlInterface = Cast<ICharacterControlInterface>(AIPawn))
            {
                ControlInterface->InputAttack();
                return EBTNodeResult::Succeeded;
            }

            UE_LOG(LogTemp, Warning, TEXT("BTTask_Attack: Pawn does not implement ICharacterControlInterface"));
        }
    }

    return EBTNodeResult::Failed;
}