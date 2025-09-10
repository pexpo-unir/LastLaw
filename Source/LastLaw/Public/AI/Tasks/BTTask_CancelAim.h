// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_CancelAim.generated.h"

/**
 * 
 */
UCLASS()
class LASTLAW_API UBTTask_CancelAim : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UBTTask_CancelAim();

protected:
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};