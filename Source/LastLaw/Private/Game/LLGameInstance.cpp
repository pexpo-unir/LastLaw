// Copyright Pablo Exposito Palomo.


#include "Game/LLGameInstance.h"

#include "Kismet/GameplayStatics.h"

void ULLGameInstance::StartNewGame()
{
    PendingGameLevel = GameLevelName;
    UGameplayStatics::OpenLevel(this, GameLevelName); // TODO: LoadingMapName
}

void ULLGameInstance::LoadMainMenu()
{
    UGameplayStatics::OpenLevel(this, MainMenuMapName);
}

void ULLGameInstance::QuitGame(UObject* InWorldContext)
{
    UKismetSystemLibrary::QuitGame(InWorldContext, nullptr, EQuitPreference::Quit, true);
}