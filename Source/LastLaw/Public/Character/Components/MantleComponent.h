// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "MantleComponent.generated.h"

class ALLCharacterBase;

USTRUCT(BlueprintType)
struct FMantleParams
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly)
    float MantleHeight = 0.0f;

    UPROPERTY(BlueprintReadOnly)
    FVector WarpTarget = FVector::ZeroVector;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LASTLAW_API UMantleComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UMantleComponent(const FObjectInitializer& ObjectInitializer);

    /**
     * Attempts to trigger a mantle immediately based on current character conditions.
     * Requires the character to be facing a valid obstacle and either pressing the jump input
     * or standing still in front of a scalable surface.
     *
     * Called typically when the player presses the jump button.
     *
     * @return true if a mantle was successfully initiated.
     */
    bool TryMantle();

    /**
     * Attempts to initiate an automatic mantle when the character is moving toward a low obstacle (1m).
     * Starts a short delay timer before executing the mantle, allowing the player to commit to the climb.
     * The mantle is only performed if the obstacle is still valid when the timer expires.
     *
     * Called typically from movement-related logic (e.g., Tick or movement input).
     *
     * @return true if the auto-mantle timer was started or the mantle was already in progress.
     */
    bool TryAutoMantleOnMove();

    /**
     * Cancels any pending automatic mantle action that was triggered by movement.
     * This should be called if the player changes state, stops moving, rotates away,
     * or performs another action that invalidates the auto-mantle.
     */
    void CancelAutoMantleOnMove();

    ALLCharacterBase* GetLLCharacterOwner() const;

protected:
    virtual void BeginPlay() override;

    /**
     * Attempts to detect a mantle opportunity in front of the character.
     * If valid, fills OutParams with the mantle height and target location.
     *
     * @param OutParams Struct that will be populated with calculated mantle parameters.
     * @return true if a valid mantle opportunity was found, false otherwise.
     */
    bool TryCalculateMantleParams(FMantleParams& OutParams) const;

    /**
     * Performs a horizontal trace in front of the character to detect a potential obstacle.
     *
     * @param OutImpactPoint Will contain the impact point if an obstacle is hit.
     * @return true if an obstacle was detected, false otherwise.
     */
    bool DetectObstacleInFront(FVector& OutImpactPoint) const;

    /**
     * Performs a vertical trace from a given point to find a suitable surface to mantle onto.
     *
     * @param ImpactPoint The starting point for the downward trace.
     * @param OutSurfacePoint Will contain the surface point if one is found.
     * @return true if a valid surface was detected, false otherwise.
     */
    bool FindMantleSurfaceFromImpactPoint(const FVector& ImpactPoint, FVector& OutSurfacePoint) const;

    /**
     * Validates whether the given mantle height is within the allowed range.
     *
     * @param MantleHeight The height difference to validate.
     * @return true if the height is within the acceptable mantle range.
     */
    bool IsMantleHeightInRange(float MantleHeight) const;

    /**
     * Calculates the final world position the character should move to when performing a mantle.
     * Takes root motion and surface location into account.
     *
     * @param SurfacePoint The detected surface point where the mantle will land.
     * @param ActorLocation The current world location of the character.
     * @return The target world location for the mantle warp.
     */
    FVector CalculateMantleTargetLocation(const FVector& SurfacePoint, const FVector& ActorLocation) const;

    UPROPERTY(Transient, DuplicateTransient)
    TObjectPtr<ALLCharacterBase> LLCharacterOwner;

    UPROPERTY(EditAnywhere, Category="Character Mantle")
    TObjectPtr<UAnimMontage> MantleMontage1M;

    UPROPERTY(EditAnywhere, Category="Character Mantle")
    TObjectPtr<UAnimMontage> MantleMontage2M;

    UPROPERTY(EditAnywhere, Category="Character Mantle")
    float DistanceToDetectMantleHeight = 100.0f;

    UPROPERTY(EditAnywhere, Category="Character Mantle")
    float MantleHeightDistance2M = 50.0f;

    UPROPERTY(EditAnywhere, Category="Character Mantle")
    float MantleHeightDistance1M = 5.0f;

    UPROPERTY(EditAnywhere, Category="Character Mantle")
    float MinimumMantleHeight = 5.0f;

    UPROPERTY(EditAnywhere, Category="Character Mantle")
    float MaximumMantleHeight = 150.0f;

    UPROPERTY(EditAnywhere, Category="Character Mantle")
    float MantleHoldTime = 0.3f;

    UPROPERTY(EditAnywhere, Category="Character Mantle")
    bool bAutoMantleFor1M = true;

    UPROPERTY(EditAnywhere, Category = "Character Mantle")
    TEnumAsByte<ECollisionChannel> MantleTraceChannel = ECC_WorldStatic;

private:
    UPROPERTY(Transient, DuplicateTransient)
    FTimerHandle MantleTimerHandle;

    UPROPERTY(EditDefaultsOnly, Category="Character Mantle")
    FName MantleWarpTargetName = FName("Edge Mantle");

    UPROPERTY(EditDefaultsOnly, Category="Character Mantle")
    FName MantleHeightTraceName = FName("Mantle Height Trace");

    void PerformMantle(const FMantleParams& MantleParams);

    void FinishMantle() const;

    void ClearMantleTimer();
};