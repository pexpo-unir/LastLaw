// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Runtime/AIModule/Classes/AIController.h"

#include "LLEnemyController.generated.h"

class UAISenseConfig_Hearing;
struct FAIStimulus;
class UAISenseConfig_Sight;
class UAISenseConfig_Damage;
class UBehaviorTreeComponent;

UCLASS()
class LASTLAW_API ALLEnemyController : public AAIController
{
    GENERATED_BODY()

public:
    ALLEnemyController();

    // IGenericTeamAgentInterface
    /** Assigns Team Agent to given TeamID */
    virtual void SetGenericTeamId(const FGenericTeamId& InTeamID) override;

    /** Retrieved owner attitude toward given Other object */
    virtual ETeamAttitude::Type GetTeamAttitudeTowards(const AActor& Other) const override;
    // ~ IGenericTeamAgentInterface

    UFUNCTION(BlueprintCallable, Category="Team")
    void SetTeamIdUint8(uint8 NewTeamId)
    {
        SetGenericTeamId(FGenericTeamId(NewTeamId));
    }

    UFUNCTION(BlueprintPure, Category="Team")
    uint8 GetTeamIdUint8() const
    {
        return GetGenericTeamId().GetId();
    }

    void StopAI();

protected:
    virtual void OnPossess(APawn* InPawn) override;

    UPROPERTY(EditDefaultsOnly, Category = "AI")
    TObjectPtr<UBehaviorTree> BehaviorTreeAsset;

    UPROPERTY()
    TObjectPtr<UBehaviorTreeComponent> BehaviorTreeComponent;

    UPROPERTY()
    TObjectPtr<UAISenseConfig_Sight> SightConfig;

    UPROPERTY()
    TObjectPtr<UAISenseConfig_Damage> DamageConfig;

    UPROPERTY()
    TObjectPtr<UAISenseConfig_Hearing> HearingConfig;

    UFUNCTION()
    void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

public:
    UFUNCTION(BlueprintCallable, Category="AI")
    void InitializePatrolPath(APawn* InPawn);

    bool IsSightOnActor(UAIPerceptionComponent* Perception, AActor* Actor);

protected: // Black Board Keys
    UPROPERTY(EditDefaultsOnly, Category="AI")
    FName BBKey_TargetActor = TEXT("TargetActor");

    UPROPERTY(EditDefaultsOnly, Category="AI")
    FName BBKey_TargetLocation = TEXT("TargetLocation");

    UPROPERTY(EditDefaultsOnly, Category="AI")
    FName BBKey_PatrolPath = TEXT("PatrolPath");

    UPROPERTY(EditDefaultsOnly, Category="AI")
    FName BBKey_PatrolIndex = TEXT("PatrolIndex");

    UPROPERTY(EditDefaultsOnly, Category="AI")
    FName BBKey_PatrolReverse = TEXT("PatrolReverse");
};