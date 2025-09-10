// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Character/LLCharacterBase.h"
#include "Interaction/EnemyInterface.h"

#include "LLEnemyCharacter.generated.h"

class APatrolPath;
/**
 * 
 */
UCLASS()
class LASTLAW_API ALLEnemyCharacter : public ALLCharacterBase, public IEnemyInterface
{
    GENERATED_BODY()

public:
    ALLEnemyCharacter(const FObjectInitializer& ObjectInitializer);

    virtual void HighlightActor() override;
    virtual void UnHighlightActor() override;

    // IDamageableInterface
    virtual void OnHealthChanged_Implementation(float OldHealth, float NewHealth, float Delta, AActor* InInstigator,
                                                AActor* InCauser) override;
    virtual void OnOutOfHealth_Implementation() override;
    // ~ IDamageableInterface

    // ICharacterControlInterface
    virtual void InputMove(const FVector2D& Direction) override;
    virtual void InputAim() override;
    virtual void InputCancelAim() override;
    virtual FVector GetAimingLocation() const override;
    virtual void InputAttack() override;
    // ~ ICharacterControlInterface

    /**
     * Retrieves the patrol path assigned to this actor.
     *
     * This function returns the APatrolPath object that has been assigned from the editor.
     * If no patrol path has been set, the function will return nullptr.
     *
     * @return Pointer to the assigned APatrolPath, or nullptr otherwise.
     */
    APatrolPath* GetPatrolPath() const;

    UFUNCTION(BlueprintCallable, Category="AI")
    void SetPatrolPath(APatrolPath* Path);

protected:
    UPROPERTY(EditInstanceOnly, Category="Patrol")
    TObjectPtr<APatrolPath> PatrolPathActor;

    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<class UFloatingHealthBarComponent> FloatingHealthBarComponent;

    FTimerHandle FloatingHealthBarHideTimerHandle;

    UPROPERTY(EditDefaultsOnly, Category="Enemy Character | Floating Health Bar")
    float FloatingHealthBarHideDelay = 0.155f;
};