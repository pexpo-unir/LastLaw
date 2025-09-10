// Copyright Pablo Exposito Palomo.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "LLPlayerController.generated.h"

struct FAbilitySlotViewData;
class UInventoryViewModel;
class UInventoryWidget;
class IEnemyInterface;
class ALLPlayerCharacter;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnToggleInventory, bool, bVisible);

/**
 * 
 */
UCLASS()
class LASTLAW_API ALLPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    ALLPlayerController();

    UPROPERTY(BlueprintAssignable, Category = "Player Controller | Inventory")
    FOnToggleInventory OnToggleInventory;

    void SetAbilitySlotData(const FAbilitySlotViewData& Data);

    UFUNCTION(BlueprintCallable, Category="Player Controller | Pause Menu | Actions")
    void ResumeGame();

    UFUNCTION(BlueprintCallable, Category="Player Controller | Pause Menu | Actions")
    void RestartCurrentLevel();

    UFUNCTION(BlueprintCallable, Category="Player Controller | Pause Menu | Actions")
    void GoToMainMenu();

    UFUNCTION(BlueprintCallable, Category="Player Controller | Pause Menu | Actions")
    void QuitGame();

protected:
    virtual void BeginPlay() override;
    virtual void PlayerTick(float DeltaTime) override;
    virtual void SetupInputComponent() override;

private:
    UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = true))
    TObjectPtr<ALLPlayerCharacter> ControlledCharacter;

    UPROPERTY(EditAnywhere, Category="Player Controller | Input")
    TObjectPtr<UInputMappingContext> CommonInputMappingContext;

    UPROPERTY(EditAnywhere, Category="Player Controller | Input")
    TObjectPtr<UInputMappingContext> GameplayInputMappingContext;

    UPROPERTY(EditAnywhere, Category="Player Controller | Input")
    TObjectPtr<UInputMappingContext> UIInputMappingContext;

    UPROPERTY(EditAnywhere, Category="Player Controller | Input")
    TObjectPtr<UInputAction> MoveAction;

    UPROPERTY(EditAnywhere, Category="Player Controller | Input")
    TObjectPtr<UInputAction> JumpAction;

    UPROPERTY(EditAnywhere, Category="Player Controller | Input")
    TObjectPtr<UInputAction> CrouchAction;

    UPROPERTY(EditAnywhere, Category="Player Controller | Input")
    TObjectPtr<UInputAction> AimAction;

    UPROPERTY(EditAnywhere, Category="Player Controller | Input")
    TObjectPtr<UInputAction> AttackAction;

    void InputActionMove(const FInputActionValue& InputActionValue);
    void InputActionStopMove(const FInputActionValue& InputActionValue);

    void InputActionJump(const FInputActionValue& InputActionValue);

    void InputActionCrouch(const FInputActionValue& InputActionValue);

    void InputActionStartAim(const FInputActionValue& InputActionValue);
    void InputActionStopAim(const FInputActionValue& InputActionValue);

    void InputActionAttack(const FInputActionValue& InputActionValue);

    UPROPERTY(EditAnywhere, Category="Player Controller | Input")
    TObjectPtr<UInputAction> AbilitySlot1Action;

    UPROPERTY(EditAnywhere, Category="Player Controller | Input")
    TObjectPtr<UInputAction> AbilitySlot2Action;

    UPROPERTY(EditAnywhere, Category="Player Controller | Input")
    TObjectPtr<UInputAction> AbilitySlot3Action;

    UPROPERTY(EditAnywhere, Category="Player Controller | Input")
    TObjectPtr<UInputAction> AbilitySlot4Action;

    void InputActionAbilitySlot1(const FInputActionValue& InputActionValue);
    void InputActionAbilitySlot2(const FInputActionValue& InputActionValue);
    void InputActionAbilitySlot3(const FInputActionValue& InputActionValue);
    void InputActionAbilitySlot4(const FInputActionValue& InputActionValue);

    // Targeting
    TScriptInterface<IEnemyInterface> LastActor;
    TScriptInterface<IEnemyInterface> CurrentActor;

    // Inventory
    UPROPERTY(EditAnywhere, Category="Player Controller | Input")
    TObjectPtr<UInputAction> ToggleInventoryAction;

    void InputActionToggleInventory(const FInputActionValue& InputActionValue);

    UPROPERTY(EditDefaultsOnly, Category = "Player Controller | Inventory")
    TSubclassOf<UInventoryWidget> InventoryWidgetClass;

    UPROPERTY()
    TObjectPtr<UInventoryWidget> InventoryWidgetInstance;

    UPROPERTY(EditDefaultsOnly, Category="Player Controller | Inventory")
    TSubclassOf<UInventoryViewModel> InventoryViewModelClass;

    UPROPERTY()
    TObjectPtr<UInventoryViewModel> InventoryViewModelInstance;

    // Pause Menu
    UPROPERTY(EditAnywhere, Category="Player Controller | Input")
    TObjectPtr<UInputAction> TogglePauseMenuAction;

    void InputActionTogglePauseMenu(const FInputActionValue& InputActionValue);
    void TogglePauseMenu();

    UPROPERTY(EditDefaultsOnly, Category="Player Controller | Pause Menu")
    TSoftClassPtr<UUserWidget> PauseMenuClass;

    UPROPERTY(Transient)
    TObjectPtr<UUserWidget> PauseMenuInstance = nullptr;
};