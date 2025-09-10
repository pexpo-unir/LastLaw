// Copyright Pablo Exposito Palomo.


#include "Character/LLEnemyCharacter.h"

#include "LastLawGameplayTags.h"
#include "AI/LLEnemyController.h"
#include "AbilitySystem/LLAbilitySystemComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "Inventory/EquippableItemInterface.h"
#include "Runtime/AIModule/Classes/BehaviorTree/BlackboardComponent.h"
#include "UI/Combat/FloatingHealthBarComponent.h"

ALLEnemyCharacter::ALLEnemyCharacter(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    FloatingHealthBarComponent = CreateDefaultSubobject<
        UFloatingHealthBarComponent>(TEXT("FloatingHealthBarComponent"));
    FloatingHealthBarComponent->SetupAttachment(RootComponent);

    // TODO: Default value...
    static ConstructorHelpers::FClassFinder<UUserWidget> WidgetClass(
        TEXT("/Game/Blueprints/UI/Combat/WBP_FloatingHealthBar"));
    if (WidgetClass.Succeeded())
    {
        FloatingHealthBarComponent->SetWidgetClass(WidgetClass.Class);
    }

    FloatingHealthBarComponent->SetDrawSize(FVector2D(128.0f, 16.0f));
    FloatingHealthBarComponent->SetDrawAtDesiredSize(false);

    // TODO: Should be done like this?
    AIControllerClass = ALLEnemyController::StaticClass();
}

void ALLEnemyCharacter::HighlightActor()
{
    GetMesh()->SetCustomDepthStencilValue(10); // TODO: GLOBALS

    for (auto TupleEquippedItem : EquippedItems)
    {
        if (AActor* EquippedItem = TupleEquippedItem.Value;
            EquippedItem->GetClass()->ImplementsInterface(UEquippableItemInterface::StaticClass()))
        {
            IEquippableItemInterface::Execute_SetCustomDepth(EquippedItem, true, 10);
        }
    }

    FloatingHealthBarComponent->SetVisibility(true);
}

void ALLEnemyCharacter::UnHighlightActor()
{
    GetMesh()->SetCustomDepthStencilValue(0); // TODO: GLOBALS
    for (auto TupleEquippedItem : EquippedItems)
    {
        if (AActor* EquippedItem = TupleEquippedItem.Value;
            EquippedItem->GetClass()->ImplementsInterface(UEquippableItemInterface::StaticClass()))
        {
            IEquippableItemInterface::Execute_SetCustomDepth(EquippedItem, true, 0);
        }
    }

    FTimerManager& WorldTimerManager = GetWorldTimerManager();
    WorldTimerManager.ClearTimer(FloatingHealthBarHideTimerHandle);
    WorldTimerManager.SetTimer(
        FloatingHealthBarHideTimerHandle,
        [this] {
            FloatingHealthBarComponent->SetVisibility(false);
        },
        FloatingHealthBarHideDelay, false);
}

void ALLEnemyCharacter::OnHealthChanged_Implementation(float OldHealth, float NewHealth, float Delta,
                                                       AActor* InInstigator, AActor* InCauser)
{
    Super::OnHealthChanged_Implementation(OldHealth, NewHealth, Delta, InInstigator, InCauser);

    if (FloatingHealthBarComponent)
    {
        FloatingHealthBarComponent->UpdateHealthBar(NewHealth);
    }
}

void ALLEnemyCharacter::OnOutOfHealth_Implementation()
{
    Super::OnOutOfHealth_Implementation();

    if (ALLEnemyController* EC = Cast<ALLEnemyController>(GetController()))
    {
        EC->StopAI();
    }
}

void ALLEnemyCharacter::InputMove(const FVector2D& Direction)
{
    Super::InputMove(Direction);
}

void ALLEnemyCharacter::InputAim()
{
    const FGameplayTagContainer AimTags = FGameplayTagContainer(FLastLawGameplayTags::Get().Ability_Aim);
    AbilitySystemComponent->TryActivateAbilitiesByTag(AimTags);
}

void ALLEnemyCharacter::InputCancelAim()
{
    const FGameplayTagContainer AimTags = FGameplayTagContainer(FLastLawGameplayTags::Get().Ability_Aim);
    AbilitySystemComponent->CancelAbilities(&AimTags);
}

FVector ALLEnemyCharacter::GetAimingLocation() const
{
    if (const ALLEnemyController* EnemyController = Cast<ALLEnemyController>(Controller))
    {
        if (const UBlackboardComponent* Blackboard = EnemyController->GetBlackboardComponent())
        {
            return Blackboard->GetValue<UBlackboardKeyType_Vector>(FName("TargetActorLocation"));
        }
    }

    return FVector::ZeroVector;
}

void ALLEnemyCharacter::InputAttack()
{
    const FGameplayTagContainer AttackTags = FGameplayTagContainer(FLastLawGameplayTags::Get().Ability_Attack);
    AbilitySystemComponent->TryActivateAbilitiesByTag(AttackTags);
}

APatrolPath* ALLEnemyCharacter::GetPatrolPath() const
{
    return PatrolPathActor;
}

void ALLEnemyCharacter::SetPatrolPath(APatrolPath* Path)
{
    PatrolPathActor = Path;
}

void ALLEnemyCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (FloatingHealthBarComponent)
    {
        FloatingHealthBarComponent->SetVisibility(false);
        FloatingHealthBarComponent->ConfigureHealthBar(GetHealthFromAttributeSet(), GetMaxHealthFromAttributeSet());
    }
}