// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CharacterControlInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(Blueprintable)
class UCharacterControlInterface : public UInterface
{
    GENERATED_BODY()
};

/**
 * 
 */
class LASTLAW_API ICharacterControlInterface
{
    GENERATED_BODY()

public:
    virtual void InputMove(const FVector2D& Direction) = 0;
    virtual void InputStopMove() = 0;

    virtual void InputJump() = 0;

    virtual void InputCrouch() = 0;

    virtual void InputAim() = 0;
    virtual void InputCancelAim() = 0;

    virtual FVector GetAimingLocation() const = 0;

    virtual void InputAttack() = 0;
};