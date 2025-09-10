// Copyright Pablo Exposito Palomo.


#include "AI/Tasks/BTTask_CancelAim.h"

#include "AIController.h"
#include "Character/CharacterControlInterface.h"

UBTTask_CancelAim::UBTTask_CancelAim()
{
    NodeName = TEXT("Cancel Aim");
}

EBTNodeResult::Type UBTTask_CancelAim::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    if (const AAIController* AIController = OwnerComp.GetAIOwner())
    {
        if (APawn* AIPawn = AIController->GetPawn())
        {
            if (ICharacterControlInterface* ControlInterface = Cast<ICharacterControlInterface>(AIPawn))
            {
                ControlInterface->InputCancelAim();
                return EBTNodeResult::Succeeded;
            }

            UE_LOG(LogTemp, Warning, TEXT("BTTask_CancelAim: Pawn does not implement ICharacterControlInterface"));
        }
    }

    return EBTNodeResult::Failed;
}