// Copyright Pablo Exposito Palomo.


#include "Character/Components/MantleComponent.h"

#include "Character/LLCharacterBase.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

UMantleComponent::UMantleComponent(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    PrimaryComponentTick.TickGroup = TG_DuringPhysics;
    PrimaryComponentTick.bStartWithTickEnabled = false;
    PrimaryComponentTick.bCanEverTick = true;
}

bool UMantleComponent::TryMantle()
{
    if (!LLCharacterOwner || LLCharacterOwner->IsAiming() || LLCharacterOwner->bIsCrouched)
    {
        return false;
    }

    if (!MantleMontage1M || !MantleMontage2M)
    {
        UE_LOG(LogTemp, Warning, TEXT("MantleMontage1M or MantleMontage2M not set."));
        return false;
    }

    FMantleParams MantleParams;
    if (!TryCalculateMantleParams(MantleParams))
    {
        return false;
    }

    PerformMantle(MantleParams);

    return true;
}

bool UMantleComponent::TryAutoMantleOnMove()
{
    if (!LLCharacterOwner || LLCharacterOwner->IsAiming() || LLCharacterOwner->bIsCrouched)
    {
        return false;
    }

    if (!MantleMontage1M || !MantleMontage2M)
    {
        UE_LOG(LogTemp, Warning, TEXT("MantleMontage1M or MantleMontage2M not set."));
        return false;
    }

    if (!LLCharacterOwner->GetIsTryingToMove() || !bAutoMantleFor1M)
    {
        return false;
    }

    FMantleParams MantleParams;
    if (!TryCalculateMantleParams(MantleParams))
    {
        return false;
    }

    // Auto-mantle only for 1m
    if (MantleParams.MantleHeight >= MantleHeightDistance2M)
    {
        return false;
    }

    if (!GetWorld()->GetTimerManager().IsTimerActive(MantleTimerHandle))
    {
        GetWorld()->GetTimerManager().SetTimer(MantleTimerHandle, [this] {
            // TODO: Think of another way...
            // Checking again. The character may have changed direction and is no longer looking at the climbable object.
            if (FMantleParams OutParams; TryCalculateMantleParams(OutParams))
            {
                if (OutParams.MantleHeight < MantleHeightDistance2M)
                {
                    PerformMantle(OutParams);
                }
            }
        }, MantleHoldTime, false);

        return true;
    }

    return false;
}

void UMantleComponent::CancelAutoMantleOnMove()
{
    ClearMantleTimer();
}

ALLCharacterBase* UMantleComponent::GetLLCharacterOwner() const
{
    return LLCharacterOwner;
}

void UMantleComponent::BeginPlay()
{
    Super::BeginPlay();

    AActor* Owner = GetOwner();
    if (!Owner)
    {
        UE_LOG(LogTemp, Error, TEXT("UMantleComponent::BeginPlay() -> GetOwner() is null."));
        return;
    }

    LLCharacterOwner = Cast<ALLCharacterBase>(Owner);
    if (!LLCharacterOwner)
    {
        UE_LOG(LogTemp, Error, TEXT("UMantleComponent::BeginPlay() -> LLCharacterOwner is null."));
    }
}

bool UMantleComponent::TryCalculateMantleParams(FMantleParams& OutParams) const
{
    FVector ImpactPoint;
    if (!DetectObstacleInFront(ImpactPoint))
    {
        return false;
    }

    FVector SurfacePoint;
    if (!FindMantleSurfaceFromImpactPoint(ImpactPoint, SurfacePoint))
    {
        return false;
    }

    const float Height = SurfacePoint.Z - LLCharacterOwner->GetActorLocation().Z;
    if (!IsMantleHeightInRange(Height))
    {
        UE_LOG(LogTemp, Log, TEXT("Mantle height out of range: %f"), Height);
        return false;
    }

    OutParams.MantleHeight = Height;
    OutParams.WarpTarget = CalculateMantleTargetLocation(SurfacePoint, LLCharacterOwner->GetActorLocation());

    return true;
}

bool UMantleComponent::DetectObstacleInFront(FVector& OutImpactPoint) const
{
    FVector Start = LLCharacterOwner->GetActorLocation();
    FVector End = Start + LLCharacterOwner->GetActorForwardVector() * DistanceToDetectMantleHeight;

    FCollisionQueryParams Params(MantleHeightTraceName, false, LLCharacterOwner);

    FHitResult Hit;
    if (!GetWorld()->LineTraceSingleByChannel(Hit, Start, End, MantleTraceChannel, Params))
    {
        return false;
    }

    OutImpactPoint = Hit.ImpactPoint;
    return true;
}

bool UMantleComponent::FindMantleSurfaceFromImpactPoint(const FVector& ImpactPoint, FVector& OutSurfacePoint) const
{
    constexpr float VerticalTraceHeight = 300.0f;
    constexpr float VerticalTraceDepth = 500.0f;
    constexpr float EdgeInwardOffset = 2.0f;

    FVector Start = ImpactPoint + FVector(0, 0, VerticalTraceHeight)
                    + LLCharacterOwner->GetActorForwardVector() * EdgeInwardOffset;
    FVector End = Start - FVector(0, 0, VerticalTraceDepth);

    FCollisionQueryParams Params(MantleHeightTraceName, false, LLCharacterOwner);

    FHitResult Hit;
    if (!GetWorld()->LineTraceSingleByChannel(Hit, Start, End, MantleTraceChannel, Params))
    {
        return false;
    }

    OutSurfacePoint = Hit.ImpactPoint;
    return true;
}

bool UMantleComponent::IsMantleHeightInRange(const float MantleHeight) const
{
    return MantleHeight >= MinimumMantleHeight && MantleHeight <= MaximumMantleHeight;
}

FVector UMantleComponent::CalculateMantleTargetLocation(const FVector& SurfacePoint, const FVector& ActorLocation) const
{
    const FTransform TotalRootMotion = MantleMontage2M->ExtractRootMotionFromTrackRange(
        0, MantleMontage2M->CalculateSequenceLength());
    const FVector LocalRootMotionXY(TotalRootMotion.GetTranslation().X, TotalRootMotion.GetTranslation().Y, 0.0f);

    const FVector WorldOffset = LLCharacterOwner->GetMesh()->GetComponentTransform().TransformVector(LocalRootMotionXY);
    const FVector FinalPositionXY = ActorLocation + WorldOffset;

    constexpr float MantleSurfaceOffset = 5.0f;
    return FVector(FinalPositionXY.X, FinalPositionXY.Y, SurfacePoint.Z + MantleSurfaceOffset);
}

void UMantleComponent::PerformMantle(const FMantleParams& MantleParams)
{
    check(LLCharacterOwner)

    LLCharacterOwner->AddOrUpdateWarpTargetFromLocation(MantleWarpTargetName, MantleParams.WarpTarget);

    UAnimMontage* MantleMontage = MantleParams.MantleHeight >= MantleHeightDistance2M
                                      ? MantleMontage2M
                                      : MantleMontage1M;
    if (!MantleMontage)
    {
        UE_LOG(LogTemp, Error, TEXT("MantleMontage not valid."));
        return;
    }

    LLCharacterOwner->GetCharacterMovement()->SetMovementMode(MOVE_Flying);
    LLCharacterOwner->GetCharacterMovement()->StopMovementImmediately();

    LLCharacterOwner->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    if (APlayerController* PC = Cast<APlayerController>(LLCharacterOwner->GetController()))
    {
        PC->DisableInput(PC);
    }

    LLCharacterOwner->PlayAnimMontage(MantleMontage);

    const float MontageDuration = MantleMontage->GetPlayLength();

    GetWorld()->GetTimerManager().SetTimer(MantleTimerHandle, [this] {
        FinishMantle();
        ClearMantleTimer();
    }, MontageDuration, false);
}

void UMantleComponent::FinishMantle() const
{
    check(LLCharacterOwner)

    LLCharacterOwner->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    LLCharacterOwner->GetCharacterMovement()->SetMovementMode(MOVE_Walking);

    if (APlayerController* PC = Cast<APlayerController>(LLCharacterOwner->GetController()))
    {
        PC->EnableInput(PC);
    }
}

void UMantleComponent::ClearMantleTimer()
{
    if (GetWorld()->GetTimerManager().IsTimerActive(MantleTimerHandle))
    {
        GetWorld()->GetTimerManager().ClearTimer(MantleTimerHandle);
    }
}