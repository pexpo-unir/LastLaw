// Copyright Pablo Exposito Palomo.


#include "Player/LLPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "LastLawGameplayTags.h"
#include "AbilitySystem/AbilityInputID.h"
#include "AbilitySystem/LLAbilitySystemComponent.h"
#include "Blueprint/UserWidget.h"
#include "Character/LLPlayerCharacter.h"
#include "Game/LLGameInstance.h"
#include "Interaction/EnemyInterface.h"
#include "Kismet/GameplayStatics.h"
#include "UI/HUD/AbilitySlotViewModel.h"
#include "UI/HUD/HUDViewModel.h"
#include "UI/HUD/LLHUD.h"
#include "UI/Inventory/InventoryViewModel.h"
#include "UI/Inventory/InventoryWidget.h"

ALLPlayerController::ALLPlayerController()
{
}

void ALLPlayerController::SetAbilitySlotData(const FAbilitySlotViewData& Data)
{
    GetHUD<ALLHUD>()->GetHUDViewModel()->SetAbilitySlotData(Data);
}

void ALLPlayerController::ResumeGame()
{
    TogglePauseMenu();
}

void ALLPlayerController::RestartCurrentLevel()
{
    if (ULLGameInstance* GI = Cast<ULLGameInstance>(GetGameInstance()))
    {
        GI->StartNewGame();
    }
}

void ALLPlayerController::GoToMainMenu()
{
    if (ULLGameInstance* GI = Cast<ULLGameInstance>(GetGameInstance()))
    {
        GI->LoadMainMenu();
    }
}

void ALLPlayerController::QuitGame()
{
    if (ULLGameInstance* GI = Cast<ULLGameInstance>(GetGameInstance()))
    {
        GI->QuitGame(this);
    }
}

void ALLPlayerController::BeginPlay()
{
    Super::BeginPlay();

    bShowMouseCursor = true;

    // Add Input Mapping Context
    if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
        ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
    {
        Subsystem->AddMappingContext(CommonInputMappingContext, 1);
        Subsystem->AddMappingContext(GameplayInputMappingContext, 0);
    }

    ControlledCharacter = Cast<ALLPlayerCharacter>(GetPawn());
    check(ControlledCharacter);

    // TODO: Move to OnPossess.
    // Inventory ViewModel
    check(InventoryViewModelClass);

    InventoryViewModelInstance = NewObject<UInventoryViewModel>(this, InventoryViewModelClass);
    InventoryViewModelInstance->Initialize(ControlledCharacter->GetInventoryComponent());

    // Inventory Widget
    check(InventoryWidgetClass);

    InventoryWidgetInstance = CreateWidget<UInventoryWidget>(this, InventoryWidgetClass);
    InventoryWidgetInstance->ViewModel = InventoryViewModelInstance;
    InventoryWidgetInstance->AddToViewport();
    InventoryWidgetInstance->SetVisibility(ESlateVisibility::Hidden);

    // Pause Menu Widget
    if (!PauseMenuInstance)
    {
        if (UClass* PauseMenuClassWidgetClass = PauseMenuClass.IsNull() ? nullptr : PauseMenuClass.LoadSynchronous())
        {
            PauseMenuInstance = CreateWidget<UUserWidget>(this, PauseMenuClassWidgetClass);
            PauseMenuInstance->AddToViewport();
            PauseMenuInstance->SetVisibility(ESlateVisibility::Hidden);
        }
    }
}

void ALLPlayerController::PlayerTick(float DeltaTime)
{
    Super::PlayerTick(DeltaTime);

    FHitResult CursorHit;
    GetHitResultUnderCursor(ECC_Visibility, false, CursorHit);
    if (!CursorHit.bBlockingHit) return;

    LastActor = CurrentActor;
    CurrentActor = CursorHit.GetActor();

    if (LastActor)
    {
        LastActor->UnHighlightActor();
    }

    if (CurrentActor)
    {
        CurrentActor->HighlightActor();
    }

    // TODO: Using UI
    // float TimeRemaining, CooldownDuration;
    // FGameplayTagContainer GameplayTagContainer;
    // GameplayTagContainer.AddTag(FLastLawGameplayTags::Get().Ability_Cooldown);
    // ControlledCharacter->GetLastLawAbilitySystemComponent()->GetCooldownRemainingForTag(
    //     GameplayTagContainer, TimeRemaining, CooldownDuration);
    // UE_LOG(LogTemp, Display, TEXT("TimeRemaining %f"), TimeRemaining);
}

void ALLPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
    {
        // Moving
        EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this,
                                           &ALLPlayerController::InputActionMove);
        EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Completed, this,
                                           &ALLPlayerController::InputActionStopMove);

        // Jumping
        EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this,
                                           &ALLPlayerController::InputActionJump);

        // Crouching
        EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Started, this,
                                           &ALLPlayerController::InputActionCrouch);

        // Aiming
        EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this,
                                           &ALLPlayerController::InputActionStartAim);
        EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this,
                                           &ALLPlayerController::InputActionStopAim);

        // Attacking
        EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this,
                                           &ALLPlayerController::InputActionAttack);

        // Toggle Inventory
        EnhancedInputComponent->BindAction(ToggleInventoryAction, ETriggerEvent::Started, this,
                                           &ALLPlayerController::InputActionToggleInventory);

        // Ability Slots
        EnhancedInputComponent->BindAction(AbilitySlot1Action, ETriggerEvent::Triggered, this,
                                           &ALLPlayerController::InputActionAbilitySlot1);
        EnhancedInputComponent->BindAction(AbilitySlot2Action, ETriggerEvent::Triggered, this,
                                           &ALLPlayerController::InputActionAbilitySlot2);
        EnhancedInputComponent->BindAction(AbilitySlot3Action, ETriggerEvent::Triggered, this,
                                           &ALLPlayerController::InputActionAbilitySlot3);
        EnhancedInputComponent->BindAction(AbilitySlot4Action, ETriggerEvent::Triggered, this,
                                           &ALLPlayerController::InputActionAbilitySlot4);

        // Toggle Pause Menu
        EnhancedInputComponent->BindAction(TogglePauseMenuAction, ETriggerEvent::Started, this,
                                           &ALLPlayerController::InputActionTogglePauseMenu);
    }
}

void ALLPlayerController::InputActionMove(const FInputActionValue& InputActionValue)
{
    if (ControlledCharacter)
    {
        ControlledCharacter->InputMove(InputActionValue.Get<FVector2D>());
    }
}

void ALLPlayerController::InputActionStopMove(const FInputActionValue& InputActionValue)
{
    if (ControlledCharacter)
    {
        ControlledCharacter->InputStopMove();
    }
}

void ALLPlayerController::InputActionJump(const FInputActionValue& InputActionValue)
{
    if (ControlledCharacter)
    {
        ControlledCharacter->InputJump();
    }
}

void ALLPlayerController::InputActionCrouch(const FInputActionValue& InputActionValue)
{
    if (ControlledCharacter)
    {
        ControlledCharacter->InputCrouch();
    }
}

void ALLPlayerController::InputActionStartAim(const FInputActionValue& InputActionValue)
{
    if (ControlledCharacter)
    {
        ControlledCharacter->InputAim();
    }
}

void ALLPlayerController::InputActionStopAim(const FInputActionValue& InputActionValue)
{
    if (ControlledCharacter)
    {
        ControlledCharacter->InputCancelAim();
    }
}

void ALLPlayerController::InputActionAttack(const FInputActionValue& InputActionValue)
{
    if (ControlledCharacter)
    {
        ControlledCharacter->InputAttack();
    }
}

void ALLPlayerController::InputActionAbilitySlot1(const FInputActionValue& InputActionValue)
{
    if (ControlledCharacter)
    {
        ControlledCharacter->InputAbilitySlot(EAbilityInputID::AbilitySlot1);
    }
}

void ALLPlayerController::InputActionAbilitySlot2(const FInputActionValue& InputActionValue)
{
    if (ControlledCharacter)
    {
        ControlledCharacter->InputAbilitySlot(EAbilityInputID::AbilitySlot2);
    }
}

void ALLPlayerController::InputActionAbilitySlot3(const FInputActionValue& InputActionValue)
{
    if (ControlledCharacter)
    {
        ControlledCharacter->InputAbilitySlot(EAbilityInputID::AbilitySlot3);
    }
}

void ALLPlayerController::InputActionAbilitySlot4(const FInputActionValue& InputActionValue)
{
    if (ControlledCharacter)
    {
        ControlledCharacter->InputAbilitySlot(EAbilityInputID::AbilitySlot4);
    }
}

void ALLPlayerController::InputActionToggleInventory(const FInputActionValue& InputActionValue)
{
    const bool IsInventoryVisible = InventoryWidgetInstance->GetVisibility() == ESlateVisibility::Visible;

    UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
        ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());

    if (!InputSubsystem)
    {
        return;

        //Subsystem->AddMappingContext(UIInputMappingContext, 2);
    }

    if (IsInventoryVisible)
    {
        // Hide
        InputSubsystem->RemoveMappingContext(UIInputMappingContext);
        InputSubsystem->AddMappingContext(GameplayInputMappingContext, 0);

        InventoryWidgetInstance->SetVisibility(ESlateVisibility::Hidden);
        GetHUD<ALLHUD>()->SetHUDVisible(true);

        // Un-Pause game. TODO: Probably in GAME MODE, INSTANCE or STATE.
        SetPause(false);
    }
    else
    {
        // Show
        InputSubsystem->RemoveMappingContext(GameplayInputMappingContext);
        InputSubsystem->AddMappingContext(UIInputMappingContext, 0);

        InventoryWidgetInstance->RefreshInventoryWidget();
        InventoryWidgetInstance->SetVisibility(ESlateVisibility::Visible);
        GetHUD<ALLHUD>()->SetHUDVisible(false);

        // Un Pause game. TODO: Probably in GAME MODE, INSTANCE or STATE.
        SetPause(true);
    }

    OnToggleInventory.Broadcast(IsInventoryVisible);
}

void ALLPlayerController::InputActionTogglePauseMenu(const FInputActionValue& InputActionValue)
{
    TogglePauseMenu();
}

void ALLPlayerController::TogglePauseMenu()
{
    const bool IsPauseMenuVisible = PauseMenuInstance->GetVisibility() == ESlateVisibility::Visible;

    UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
        ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());

    if (!InputSubsystem)
    {
        return;
    }

    if (IsPauseMenuVisible)
    {
        // Hide
        InputSubsystem->RemoveMappingContext(UIInputMappingContext);
        InputSubsystem->AddMappingContext(GameplayInputMappingContext, 0);

        PauseMenuInstance->SetVisibility(ESlateVisibility::Hidden);
        GetHUD<ALLHUD>()->SetHUDVisible(true);

        // Un-Pause game. TODO: Probably in GAME MODE, INSTANCE or STATE.
        SetPause(false);
    }
    else
    {
        // Show
        InputSubsystem->RemoveMappingContext(GameplayInputMappingContext);
        InputSubsystem->AddMappingContext(UIInputMappingContext, 0);

        PauseMenuInstance->SetVisibility(ESlateVisibility::Visible);
        GetHUD<ALLHUD>()->SetHUDVisible(false);

        // Un Pause game. TODO: Probably in GAME MODE, INSTANCE or STATE.
        SetPause(true);
    }
}