// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_ActivateAbility.generated.h"

/**
 * 
 */
UCLASS()
class LASTLAW_API UBTTask_ActivateAbility : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UBTTask_ActivateAbility();

    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

protected:
    UPROPERTY(EditAnywhere, Category = "Ability")
    FGameplayTag AbilityTag;
};