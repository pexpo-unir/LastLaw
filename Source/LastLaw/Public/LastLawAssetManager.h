// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Engine/AssetManager.h"
#include "LastLawAssetManager.generated.h"

/**
 * 
 */
UCLASS()
class LASTLAW_API ULastLawAssetManager : public UAssetManager
{
    GENERATED_BODY()

public:
    static ULastLawAssetManager& Get();

protected:
    virtual void StartInitialLoading() override;
};