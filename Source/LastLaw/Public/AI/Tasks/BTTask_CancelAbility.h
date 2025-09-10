// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_CancelAbility.generated.h"

/**
 * 
 */
UCLASS()
class LASTLAW_API UBTTask_CancelAbility : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UBTTask_CancelAbility();

    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

protected:
    UPROPERTY(EditAnywhere, Category = "Ability")
    FGameplayTag AbilityTag;
};