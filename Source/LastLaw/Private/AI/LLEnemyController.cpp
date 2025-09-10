// Copyright Pablo Exposito Palomo.


#include "AI/LLEnemyController.h"

#include "AI/Path/PatrolPath.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Character/LLEnemyCharacter.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AIPerceptionTypes.h"
#include "Perception/AISenseConfig_Damage.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISense_Damage.h"


ALLEnemyController::ALLEnemyController()
{
    Blackboard = CreateDefaultSubobject<UBlackboardComponent>("BlackboardComponent");
    BehaviorTreeComponent = CreateDefaultSubobject<UBehaviorTreeComponent>("BehaviorTreeComponent");

    PerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("PerceptionComponent"));

    SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
    SightConfig->SightRadius = 2000.f;
    SightConfig->LoseSightRadius = 2200.f;
    SightConfig->PeripheralVisionAngleDegrees = 360.f;
    SightConfig->SetMaxAge(0.0f);
    SightConfig->DetectionByAffiliation.bDetectEnemies = true;
    SightConfig->DetectionByAffiliation.bDetectFriendlies = false;
    SightConfig->DetectionByAffiliation.bDetectNeutrals = false;

    DamageConfig = CreateDefaultSubobject<UAISenseConfig_Damage>(TEXT("DamageConfig"));
    DamageConfig->SetMaxAge(0.0f);

    HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("HearingConfig"));
    HearingConfig->HearingRange = 500.0f;
    HearingConfig->SetMaxAge(0.0f);
    HearingConfig->DetectionByAffiliation.bDetectEnemies = true;
    HearingConfig->DetectionByAffiliation.bDetectFriendlies = false;
    HearingConfig->DetectionByAffiliation.bDetectNeutrals = false;

    PerceptionComponent->ConfigureSense(*SightConfig);
    PerceptionComponent->ConfigureSense(*DamageConfig);
    PerceptionComponent->ConfigureSense(*HearingConfig);

    PerceptionComponent->SetDominantSense(SightConfig->GetSenseImplementation());

    PerceptionComponent->SetSenseEnabled(UAISense_Sight::StaticClass(), true);
    PerceptionComponent->SetSenseEnabled(UAISense_Damage::StaticClass(), true);

    PerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &ALLEnemyController::OnTargetPerceptionUpdated);
}

void ALLEnemyController::SetGenericTeamId(const FGenericTeamId& InTeamID)
{
    Super::SetGenericTeamId(InTeamID);

    if (PerceptionComponent)
    {
        PerceptionComponent->RequestStimuliListenerUpdate();
    }
}

ETeamAttitude::Type ALLEnemyController::GetTeamAttitudeTowards(const AActor& Other) const
{
    // UE_LOG(LogTemp, Log, TEXT("----------------------------------"));
    // UE_LOG(LogTemp, Log, TEXT("NAME: %s"), *GetPawn()->GetName());

    // Check actor.
    const IGenericTeamAgentInterface* OtherTeamAgent = Cast<const IGenericTeamAgentInterface>(&Other);
    if (OtherTeamAgent)
    {
        // UE_LOG(LogTemp, Log, TEXT("NAME: %s"), *Other.GetName());
        // UE_LOG(LogTemp, Log, TEXT("ACTOR: My TeamId: %d"), GetGenericTeamId().GetId());
        // UE_LOG(LogTemp, Log, TEXT("ACTOR: Other TeamId: %d"), OtherTeamAgent->GetGenericTeamId().GetId());
        // UE_LOG(LogTemp, Log, TEXT("ACTOR: Team Attitude Towards: %d"),
        //        FGenericTeamId::GetAttitude(GetGenericTeamId(), OtherTeamAgent->GetGenericTeamId()));
        // UE_LOG(LogTemp, Log, TEXT("----------------------------------"));
        return FGenericTeamId::GetAttitude(GetGenericTeamId(), OtherTeamAgent->GetGenericTeamId());
    }

    // Check controller.
    if (const APawn* OtherPawn = Cast<const APawn>(&Other))
    {
        if (const AController* OtherController = OtherPawn->GetController())
        {
            OtherTeamAgent = Cast<IGenericTeamAgentInterface>(OtherController);
            if (OtherTeamAgent)
            {
                // UE_LOG(LogTemp, Log, TEXT("NAME: %s"), *OtherController->GetName());
                // UE_LOG(LogTemp, Log, TEXT("CONTROLLER: My TeamId: %d"), GetGenericTeamId().GetId());
                // UE_LOG(LogTemp, Log, TEXT("CONTROLLER: Other TeamId: %d"), OtherTeamAgent->GetGenericTeamId().GetId());
                // UE_LOG(LogTemp, Log, TEXT("CONTROLLER: Team Attitude Towards: %d"),
                //        FGenericTeamId::GetAttitude(GetGenericTeamId(), OtherTeamAgent->GetGenericTeamId()));
                // UE_LOG(LogTemp, Log, TEXT("----------------------------------"));
                return FGenericTeamId::GetAttitude(GetGenericTeamId(), OtherTeamAgent->GetGenericTeamId());
            }
        }
    }
    // UE_LOG(LogTemp, Log, TEXT("----------------------------------"));
    return ETeamAttitude::Neutral;
}

void ALLEnemyController::StopAI()
{
    StopMovement();
    BrainComponent->StopLogic("ALLEnemyController: No Reason.");
}

void ALLEnemyController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    if (GetPawn() == nullptr || InPawn == nullptr)
    {
        UE_LOG(LogTemp, Error, TEXT("ALLEnemyController::OnPossess - Invalid InPawn."));
        return;
    }

    if (BehaviorTreeAsset && BehaviorTreeAsset->BlackboardAsset)
    {
        Blackboard->InitializeBlackboard(*BehaviorTreeAsset->BlackboardAsset);
        RunBehaviorTree(BehaviorTreeAsset);
    }

    InitializePatrolPath(InPawn);
}

bool ALLEnemyController::IsSightOnActor(UAIPerceptionComponent* Perception, AActor* Actor)
{
    if (!Perception || !Actor)
    {
        return false;
    }

    FActorPerceptionBlueprintInfo Info;
    if (!Perception->GetActorsPerception(Actor, Info))
    {
        return false;
    }

    const FAISenseID SightID = UAISense::GetSenseID<UAISense_Sight>();
    for (const FAIStimulus& Stimulus : Info.LastSensedStimuli)
    {
        if (Stimulus.Type == SightID && Stimulus.WasSuccessfullySensed())
        {
            return true;
        }
    }

    return false;
}

void ALLEnemyController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
    if (!Blackboard)
    {
        UE_LOG(LogTemp, Error, TEXT("ALLEnemyController::OnTargetPerceptionUpdated - Invalid Blackboard."));
        return;
    }

    // Any sense
    if (Stimulus.WasSuccessfullySensed())
    {
        Blackboard->SetValueAsObject(BBKey_TargetActor, Actor);
        Blackboard->SetValueAsVector(BBKey_TargetLocation, Actor->GetActorLocation());
    }
}

void ALLEnemyController::InitializePatrolPath(APawn* InPawn)
{
    if (GetPawn() == nullptr || InPawn == nullptr)
    {
        UE_LOG(LogTemp, Error, TEXT("ALLEnemyController::InitializePatrolPath - Invalid InPawn."));
        return;
    }

    // TODO: Use interface??
    const ALLEnemyCharacter* Enemy = Cast<ALLEnemyCharacter>(InPawn);

    if (APatrolPath* Path = Enemy ? Enemy->GetPatrolPath() : nullptr)
    {
        Blackboard->SetValueAsObject(BBKey_PatrolPath, Path);
    }

    Blackboard->SetValueAsInt(BBKey_PatrolIndex, 0);
    Blackboard->SetValueAsBool(BBKey_PatrolReverse, false);
}