// Copyright Pablo Exposito Palomo.


#include "AI/Services/BTService_UpdateDistanceToTarget.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTService_UpdateDistanceToTarget::UBTService_UpdateDistanceToTarget()
{
    NodeName = TEXT("Update Distance To Target");
    bNotifyBecomeRelevant = true;
    bNotifyTick = true;

    // EDITOR filters.
    TargetActorKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_UpdateDistanceToTarget, TargetActorKey),
                                   AActor::StaticClass());
    DistanceKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_UpdateDistanceToTarget, DistanceKey));
}

void UBTService_UpdateDistanceToTarget::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory,
                                                 float DeltaSeconds)
{
    Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

    const UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
    if (!Blackboard)
    {
        return;
    }

    const AActor* Target = Cast<AActor>(Blackboard->GetValueAsObject(TargetActorKey.SelectedKeyName));

    if (const APawn* ControlledPawn = OwnerComp.GetAIOwner() ? OwnerComp.GetAIOwner()->GetPawn() : nullptr;
        Target && ControlledPawn)
    {
        const float Distance = FVector::Dist(Target->GetActorLocation(), ControlledPawn->GetActorLocation());
        OwnerComp.GetBlackboardComponent()->SetValueAsFloat(DistanceKey.SelectedKeyName, Distance);
    }
}