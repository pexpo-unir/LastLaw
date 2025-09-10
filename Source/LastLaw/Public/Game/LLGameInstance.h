// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "LLGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class LASTLAW_API ULLGameInstance : public UGameInstance
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable)
    void StartNewGame();

    UFUNCTION(BlueprintCallable)
    void LoadMainMenu();

    UFUNCTION(BlueprintCallable)
    void QuitGame(UObject* InWorldContext);

    FName GetPendingGameLevel() const
    {
        return PendingGameLevel;
    }

private:
    FName PendingGameLevel;

    UPROPERTY(EditDefaultsOnly)
    FName MainMenuMapName = TEXT("MainMenu");

    UPROPERTY(EditDefaultsOnly)
    FName LoadingMapName = TEXT("LoadingMap");

    UPROPERTY(EditDefaultsOnly)
    FName GameLevelName = TEXT("Level_01_Persistent");
};