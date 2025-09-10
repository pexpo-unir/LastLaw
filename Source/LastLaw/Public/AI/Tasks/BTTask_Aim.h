// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"

#include "BTTask_Aim.generated.h"

/**
 * 
 */
UCLASS()
class LASTLAW_API UBTTask_Aim : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UBTTask_Aim();

    UPROPERTY(EditAnywhere, Category = "Aim")
    FBlackboardKeySelector TargetLocationKey;

protected:
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

    virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

private:
    float ElapsedTime;
};