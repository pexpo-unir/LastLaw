// Copyright Pablo Exposito Palomo.


#include "AI/Services/BTService_FaceTarget.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"


UBTService_FaceTarget::UBTService_FaceTarget()
{
    NodeName = TEXT("Face Target Location");
    bNotifyTick = true;

    TargetLocationKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_FaceTarget, TargetLocationKey));
}

void UBTService_FaceTarget::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    if (const AAIController* AIController = OwnerComp.GetAIOwner())
    {
        if (APawn* Pawn = AIController->GetPawn())
        {
            const FVector TargetLocation = OwnerComp.GetBlackboardComponent()->GetValueAsVector(
                TargetLocationKey.SelectedKeyName);

            if (const FVector Direction = (TargetLocation - Pawn->GetActorLocation()).GetSafeNormal2D();
                !Direction.IsNearlyZero())
            {
                const FRotator LookAtRot = Direction.Rotation();
                Pawn->SetActorRotation(LookAtRot);
            }
        }
    }
}