// Copyright Pablo Exposito Palomo.


#include "AI/Services/BTService_UpdateTargetLocation.h"

#include "BehaviorTree/BlackboardComponent.h"

UBTService_UpdateTargetLocation::UBTService_UpdateTargetLocation()
{
    NodeName = TEXT("Update Target Location");
    bNotifyTick = true;

    TargetActorKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_UpdateTargetLocation, TargetActorKey),
                                   AActor::StaticClass());
    TargetLocationKey.
        AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_UpdateTargetLocation, TargetLocationKey));
}

void UBTService_UpdateTargetLocation::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

    UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
    if (!Blackboard)
    {
        return;
    }

    if (const AActor* TargetActor = Cast<AActor>(Blackboard->GetValueAsObject(TargetActorKey.SelectedKeyName)))
    {
        Blackboard->SetValueAsVector(TargetLocationKey.SelectedKeyName, TargetActor->GetActorLocation());
    }
    else
    {
        //Blackboard->ClearValue(TargetLocationKey.SelectedKeyName);
    }
}