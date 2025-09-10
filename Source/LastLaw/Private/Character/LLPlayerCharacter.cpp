// Copyright Pablo Exposito Palomo.


#include "Character/LLPlayerCharacter.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystem/AbilityInputID.h"
#include "AbilitySystem/LLAbilitySystemComponent.h"
#include "Camera/CameraComponent.h"
#include "Character/Components/MantleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Inventory/InventoryComponent.h"
#include "Player/LLPlayerController.h"
#include "UI/HUD/HUDViewModel.h"
#include "UI/HUD/LLHUD.h"
#include "Utils/JPMathLibrary.h"

ALLPlayerCharacter::ALLPlayerCharacter(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    // Configure camera boom and top down camera
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(GetRootComponent());
    CameraBoom->SetWorldRotation(FRotator(-35.26f, 45, 0));
    CameraBoom->TargetArmLength = 1750.0f;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 7.5f;
    CameraBoom->bDoCollisionTest = false;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bInheritPitch = false;
    CameraBoom->bInheritRoll = false;
    CameraBoom->bInheritYaw = false;

    TopDownCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCameraComponent"));
    TopDownCameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    TopDownCameraComponent->bUsePawnControlRotation = false;
}

void ALLPlayerCharacter::OnHealthChanged_Implementation(float OldHealth, float NewHealth, float Delta,
                                                        AActor* InInstigator, AActor* InCauser)
{
    Super::OnHealthChanged_Implementation(OldHealth, NewHealth, Delta, InInstigator, InCauser);

    SetHUDHealth(NewHealth);
}

void ALLPlayerCharacter::InputMove(const FVector2D& Direction)
{
    FVector ForwardDirection = TopDownCameraComponent->GetForwardVector();
    ForwardDirection.Z = 0.f;
    ForwardDirection.Normalize();

    FVector RightDirection = TopDownCameraComponent->GetRightVector();
    RightDirection.Z = 0.f;
    RightDirection.Normalize();

    // Movement
    AddMovementInput(ForwardDirection, Direction.Y);
    AddMovementInput(RightDirection, Direction.X);

    // Auto-Mantle
    if (Direction.SizeSquared() > KINDA_SMALL_NUMBER)
    {
        bIsTryingToMove = true;

        GetMantleComponent()->TryAutoMantleOnMove();
    }
}

void ALLPlayerCharacter::InputAim()
{
    AbilitySystemComponent->AbilityLocalInputPressed(static_cast<int32>(EAbilityInputID::Aim));
}

void ALLPlayerCharacter::InputCancelAim()
{
    AbilitySystemComponent->AbilityLocalInputReleased(static_cast<int32>(EAbilityInputID::Aim));
}

FVector ALLPlayerCharacter::GetAimingLocation() const
{
    if (const ALLPlayerController* PlayerController = Cast<ALLPlayerController>(Controller))
    {
        return UJPMathLibrary::GetCursorPointInWorld(PlayerController);
    }

    return FVector::ZeroVector;
}

void ALLPlayerCharacter::InputAttack()
{
    AbilitySystemComponent->AbilityLocalInputPressed(static_cast<int32>(EAbilityInputID::Shoot));
}

void ALLPlayerCharacter::InputAbilitySlot(const EAbilityInputID& AbilitySlotInput)
{
    AbilitySystemComponent->AbilityLocalInputPressed(static_cast<int32>(AbilitySlotInput));
}

void ALLPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    InitializeHUDHealth();
}

void ALLPlayerCharacter::HandleItemEquipped(const FGameplayTag& SlotTag, const FInventoryItemInstance& ItemInstance)
{
    Super::HandleItemEquipped(SlotTag, ItemInstance);

    OnItemEquipped.Broadcast(SlotTag, ItemInstance);
}

void ALLPlayerCharacter::InitializeHUDHealth()
{
    if (const ALLPlayerController* PlayerController = Cast<ALLPlayerController>(Controller))
    {
        if (const ALLHUD* HUD = PlayerController->GetHUD<ALLHUD>())
        {
            if (UHUDViewModel* ViewModel = HUD->GetHUDViewModel())
            {
                ViewModel->SetMaxHealth(GetMaxHealthFromAttributeSet());
                ViewModel->SetHealth(GetHealthFromAttributeSet());
            }
        }
    }
}

void ALLPlayerCharacter::SetHUDHealth(const float Health)
{
    if (const ALLPlayerController* PlayerController = Cast<ALLPlayerController>(Controller))
    {
        if (const ALLHUD* HUD = PlayerController->GetHUD<ALLHUD>())
        {
            if (UHUDViewModel* ViewModel = HUD->GetHUDViewModel())
            {
                ViewModel->SetHealth(Health);
            }
        }
    }
}