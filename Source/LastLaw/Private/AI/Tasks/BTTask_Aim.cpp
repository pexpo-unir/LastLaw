// Copyright Pablo Exposito Palomo.


#include "AI/Tasks/BTTask_Aim.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Character/CharacterControlInterface.h"

UBTTask_Aim::UBTTask_Aim()
{
    NodeName = TEXT("Aim");

    // Shows oinly Vectors
    TargetLocationKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_Aim, TargetLocationKey));

    bNotifyTick = true;
}

EBTNodeResult::Type UBTTask_Aim::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    APawn* AIPawn = OwnerComp.GetAIOwner()->GetPawn();

    if (ICharacterControlInterface* ControlInterface = Cast<ICharacterControlInterface>(AIPawn))
    {
        ControlInterface->InputAim();
        ElapsedTime = 0.f;
        return EBTNodeResult::InProgress;
    }

    return EBTNodeResult::Failed;
}

void UBTTask_Aim::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    Super::TickTask(OwnerComp, NodeMemory, DeltaSeconds);

    ElapsedTime += DeltaSeconds;

    if (ElapsedTime >= 2.5f) // TODO: tiempo para considerar que ya ha "apuntado"
    {
        UE_LOG(LogGameplayTags, Log, TEXT("Succeeded"));
        FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
    }
}