// Copyright Pablo Exposito Palomo.


#include "AI/Tasks/BTTask_GetNextPatrolPoint.h"

#include "NavigationSystem.h"
#include "AI/Path/PatrolPath.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_GetNextPatrolPoint::UBTTask_GetNextPatrolPoint()
{
    NodeName = TEXT("Get Next Patrol Point");

    PatrolPathKey.AllowNoneAsValue(true);
    PatrolPathKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_GetNextPatrolPoint, PatrolPathKey),
                                  APatrolPath::StaticClass());

    PatrolIndexKey.AllowNoneAsValue(false);
    PatrolIndexKey.AddIntFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_GetNextPatrolPoint, PatrolIndexKey));

    PatrolReverseKey.AllowNoneAsValue(false);
    PatrolReverseKey.AddBoolFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_GetNextPatrolPoint, PatrolReverseKey));

    PatrolLocationKey.AllowNoneAsValue(false);
    PatrolLocationKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_GetNextPatrolPoint, PatrolLocationKey));
}

EBTNodeResult::Type UBTTask_GetNextPatrolPoint::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
    if (!BB) return EBTNodeResult::Failed;

    const APatrolPath* Path = Cast<APatrolPath>(BB->GetValueAsObject(PatrolPathKey.SelectedKeyName));
    if (!Path)
    {
        UE_LOG(LogTemp, Error, TEXT("UBTTask_GetNextPatrolPoint::ExecuteTask - Invalid Patrol Path."));
        return EBTNodeResult::Failed;
    }

    const int32 Num = Path->GetNumPoints();
    if (Num <= 0) return EBTNodeResult::Failed;

    int32 Index = BB->GetValueAsInt(PatrolIndexKey.SelectedKeyName);
    bool bReverse = BB->GetValueAsBool(PatrolReverseKey.SelectedKeyName);

    // Calcular siguiente índice
    auto NextLoop = [&](int32 Current) {
        return (Current + 1) % Num;
    };

    if (bPingPong && !Path->IsClosedLoop())
    {
        if (!bReverse)
        {
            Index++;
            if (Index >= Num)
            {
                bReverse = true;
                Index = FMath::Max(Num - 2, 0); // rebota al penúltimo
            }
        }
        else
        {
            Index--;
            if (Index < 0)
            {
                bReverse = false;
                Index = (Num > 1) ? 1 : 0; // rebota al segundo
            }
        }
    }
    else
    {
        Index = NextLoop(Index);
    }

    FVector Target = Path->GetPointWorldLocation(Index);

    if (bProjectToNavMesh)
    {
        FNavLocation Projected;
        if (UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(OwnerComp.GetWorld()))
        {
            if (NavSys->ProjectPointToNavigation(Target, Projected, FVector(NavQueryExtent)))
            {
                Target = Projected.Location;
            }
        }
    }

    BB->SetValueAsInt(PatrolIndexKey.SelectedKeyName, Index);
    BB->SetValueAsBool(PatrolReverseKey.SelectedKeyName, bReverse);
    BB->SetValueAsVector(PatrolLocationKey.SelectedKeyName, Target);

    return EBTNodeResult::Succeeded;
}