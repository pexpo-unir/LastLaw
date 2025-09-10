// Copyright Pablo Exposito Palomo.


#include "LastLawAssetManager.h"

#include "LastLawGameplayTags.h"

ULastLawAssetManager& ULastLawAssetManager::Get()
{
    check(GEngine);

    ULastLawAssetManager* LastLawAssetManager = Cast<ULastLawAssetManager>(GEngine->AssetManager);
    return *LastLawAssetManager;
}

void ULastLawAssetManager::StartInitialLoading()
{
    Super::StartInitialLoading();

    FLastLawGameplayTags::InitializeNativeTags();
}