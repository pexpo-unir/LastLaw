// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"

#include "BTTask_GetNextPatrolPoint.generated.h"

/**
 * 
 */
UCLASS()
class LASTLAW_API UBTTask_GetNextPatrolPoint : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UBTTask_GetNextPatrolPoint();

    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

protected:
    // Blackboard keys
    UPROPERTY(EditAnywhere, Category="Blackboard")
    FBlackboardKeySelector PatrolPathKey;

    UPROPERTY(EditAnywhere, Category="Blackboard")
    FBlackboardKeySelector PatrolIndexKey;

    UPROPERTY(EditAnywhere, Category="Blackboard")
    FBlackboardKeySelector PatrolReverseKey;

    UPROPERTY(EditAnywhere, Category="Blackboard")
    FBlackboardKeySelector PatrolLocationKey;

    // Params
    UPROPERTY(EditAnywhere, Category="Patrol")
    bool bPingPong = true;

    UPROPERTY(EditAnywhere, Category="Navigation")
    bool bProjectToNavMesh = true;

    UPROPERTY(EditAnywhere, Category="Navigation", meta=(EditCondition="bProjectToNavMesh", ClampMin="0.0"))
    float NavQueryExtent = 80.f;
};