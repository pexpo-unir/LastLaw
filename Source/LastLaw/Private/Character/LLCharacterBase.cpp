// Copyright Pablo Exposito Palomo.


#include "Character/LLCharacterBase.h"

#include "AbilitySystemComponent.h"
#include "LastLawGameplayTags.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "MotionWarpingComponent.h"
#include "AbilitySystem/LLAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/LLGameplayAbility.h"
#include "AbilitySystem/Attributes/CharacterAttributeSet.h"
#include "AbilitySystem/Attributes/CombatAttributeSet.h"
#include "AimSystem/AimSystemComponent.h"
#include "Character/Components/MantleComponent.h"
#include "Character/Data/CharacterConfigDataAsset.h"
#include "Character/Data/CharacterReactionColorData.h"
#include "Components/CapsuleComponent.h"
#include "Inventory/EquippableItemInterface.h"
#include "Inventory/InventoryComponent.h"
#include "Inventory/InventoryItemData.h"
#include "Player/LLPlayerController.h"
#include "UI/HUD/AbilitySlotViewModel.h"

DEFINE_LOG_CATEGORY(LogLLCharacterBase);

ALLCharacterBase::ALLCharacterBase(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    PrimaryActorTick.bCanEverTick = true;

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    // Configure character movement
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 1750.0f, 0.0f);
    GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;

    // Capsule blocks visibility channel
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

    // Mantle
    MantleComponent = CreateDefaultSubobject<UMantleComponent>(TEXT("MantleComponent"));

    // Aim
    AimSystemComponent = CreateDefaultSubobject<UAimSystemComponent>(TEXT("AimSystemComponent"));

    // Anims Motion Warping
    MotionWarping = CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("MotionWarping"));

    // Inventory
    InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComponent"));
    InventoryComponent->OnItemEquipped.AddUObject(this, &ALLCharacterBase::HandleItemEquipped);

    // GAS
    AbilitySystemComponent = CreateDefaultSubobject<ULLAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
    CharacterAttributes = CreateDefaultSubobject<UCharacterAttributeSet>(TEXT("CharacterAttributes"));
    CombatAttributes = CreateDefaultSubobject<UCombatAttributeSet>(TEXT("CombatAttributes"));

    static ConstructorHelpers::FObjectFinder<UCharacterReactionColorData> DataAssetReactionColor(
        TEXT("/Game/Blueprints/Character/Data/DA_CharacterReactionColors"));
    if (DataAssetReactionColor.Succeeded())
    {
        ReactionColorData = DataAssetReactionColor.Object;
    }
    else
    {
        UE_LOG(LogLLCharacterBase, Error, TEXT( "DataAsset CharacterReactionColors not found. "
                   "Please, create at Blueprints/Character/Data/DA_CharacterReactionColors." ));
    }

    // Ground Marker
    GroundMarkerPlane = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GroundMarkerMeshComponent"));
    GroundMarkerPlane->SetupAttachment(RootComponent);
    GroundMarkerPlane->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    GroundMarkerPlane->SetGenerateOverlapEvents(false);
    GroundMarkerPlane->SetCastShadow(false);
    GroundMarkerPlane->bReceivesDecals = false;
    GroundMarkerPlane->SetRelativeLocation(FVector(0.f, 0.f, -80.f));
    GroundMarkerPlane->SetHiddenInGame(false);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> PlaneMesh(TEXT("/Engine/BasicShapes/Plane.Plane"));
    if (PlaneMesh.Succeeded())
    {
        GroundMarkerPlane->SetStaticMesh(PlaneMesh.Object);

        static ConstructorHelpers::FObjectFinder<UMaterialInterface> MI_CharacterReactionColor(
            TEXT("/Game/Blueprints/Character/CharacterReaction/MI_CharacterReactionColor"));
        if (MI_CharacterReactionColor.Succeeded())
        {
            GroundMarkerPlane->SetMaterial(0, MI_CharacterReactionColor.Object);
        }
        else
        {
            UE_LOG(LogLLCharacterBase, Error, TEXT( "Material MI_CharacterReactionColor not found. "
                       "Please, create at Blueprints/Character/CharacterReaction/MI_CharacterReactionColor." ));
        }
    }
    else
    {
        UE_LOG(LogLLCharacterBase, Error, TEXT("/Engine/BasicShapes/Plane not found."));
    }
}

bool ALLCharacterBase::IsAiming() const
{
    static const FGameplayTag AimingTag = FLastLawGameplayTags::Get().State_Aiming;
    return AbilitySystemComponent && AbilitySystemComponent->HasMatchingGameplayTag(AimingTag);
}

bool ALLCharacterBase::EquipItem(const FGameplayTag& SlotTag, const FInventoryItemInstance& ItemInstance)
{
    return InventoryComponent->EquipItem(SlotTag, ItemInstance);
}

UInventoryComponent* ALLCharacterBase::GetInventoryComponent() const
{
    return InventoryComponent;
}

UAbilitySystemComponent* ALLCharacterBase::GetAbilitySystemComponent() const
{
    return GetLastLawAbilitySystemComponent();
}

ULLAbilitySystemComponent* ALLCharacterBase::GetLastLawAbilitySystemComponent() const
{
    return AbilitySystemComponent;
}

void ALLCharacterBase::OnHealthChanged_Implementation(float OldHealth, float NewHealth, float Delta,
                                                      AActor* InInstigator, AActor* InCauser)
{
    UE_LOG(LogLLCharacterBase, Log, TEXT("[%s] Health changed from %.1f to %.1f"), *GetName(), OldHealth, NewHealth);
}

void ALLCharacterBase::OnOutOfHealth_Implementation()
{
    UE_LOG(LogLLCharacterBase, Log, TEXT("[%s] Is out of health."), *GetName());
    GroundMarkerPlane->SetVisibility(false);

    OnCharacterOutOfHealth.Broadcast();
}

void ALLCharacterBase::InputMove(const FVector2D& Direction)
{
}

void ALLCharacterBase::InputStopMove()
{
    bIsTryingToMove = false;

    GetMantleComponent()->CancelAutoMantleOnMove();
}

void ALLCharacterBase::InputJump()
{
    if (GetCharacterMovement()->IsFalling())
    {
        return;
    }

    if (GetMantleComponent()->TryMantle())
    {
        return;
    }

    Jump();
}

void ALLCharacterBase::InputCrouch()
{
    bIsCrouched ? UnCrouch() : Crouch();
}

void ALLCharacterBase::InputAim()
{
}

void ALLCharacterBase::InputCancelAim()
{
}

FVector ALLCharacterBase::GetAimingLocation() const
{
    return FVector::ZeroVector;
}

void ALLCharacterBase::InputAttack()
{
}

void ALLCharacterBase::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
    if (AbilitySystemComponent) AbilitySystemComponent->GetOwnedGameplayTags(TagContainer);
}

bool ALLCharacterBase::HasMatchingGameplayTag(FGameplayTag TagToCheck) const
{
    return AbilitySystemComponent && AbilitySystemComponent->HasMatchingGameplayTag(TagToCheck);
}

bool ALLCharacterBase::HasAllMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const
{
    return AbilitySystemComponent && AbilitySystemComponent->HasAllMatchingGameplayTags(TagContainer);
}

bool ALLCharacterBase::HasAnyMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const
{
    return AbilitySystemComponent && AbilitySystemComponent->HasAnyMatchingGameplayTags(TagContainer);
}

bool ALLCharacterBase::GetIsTryingToMove() const
{
    return bIsTryingToMove;
}

void ALLCharacterBase::AddOrUpdateWarpTargetFromLocation(const FName WarpTargetName,
                                                         const FVector& TargetLocation) const
{
    MotionWarping->AddOrUpdateWarpTargetFromLocation(WarpTargetName, TargetLocation);
}

UMantleComponent* ALLCharacterBase::GetMantleComponent() const
{
    return MantleComponent;
}

UAimSystemComponent* ALLCharacterBase::GetAimSystemComponent() const
{
    return AimSystemComponent;
}

TMap<FGameplayTag, AActor*> ALLCharacterBase::GetEquippedItems() const
{
    return EquippedItems;
}

TMap<FGameplayTag, UInventoryItemData*> ALLCharacterBase::GetEquippedItemsData() const
{
    return EquippedItemsData;
}

void ALLCharacterBase::BeginPlay()
{
    Super::BeginPlay();

    AbilitySystemComponent->InitAbilityActorInfo(this, this);

    if (CharacterAttributes)
    {
        CharacterAttributes->OnHealthChanged.AddUObject(this, &ALLCharacterBase::HandleHealthChanged);
        CharacterAttributes->OnOutOfHealth.AddUObject(this, &ALLCharacterBase::HandleOutOfHealth);
        CharacterAttributes->OnMovementSpeedChanged.AddUObject(this, &ALLCharacterBase::HandleMovementSpeedChanged);
    }

    if (AbilitySystemComponent && CharacterConfig)
    {
        AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
                                  CharacterAttributes->GetMovementSpeedAttribute())
                              .AddUObject(this, &ALLCharacterBase::OnMoveSpeedAttributeChanged);

        // Abilities
        for (const FCharacterAbilityEntry& AbilityEntry : CharacterConfig->Abilities)
        {
            if (!AbilityEntry.AbilityClass)
            {
                continue;
            }

            FGameplayAbilitySpec Spec(AbilityEntry.AbilityClass, AbilityEntry.AbilityLevel);

            // Players have input binding. AI does not.
            if (AbilityEntry.AbilityInputID != EAbilityInputID::None)
            {
                Spec.InputID = static_cast<int32>(AbilityEntry.AbilityInputID);
            }

            AbilitySystemComponent->GiveAbility(Spec);

            // Human character.
            if (IsAbilitySlot(AbilityEntry.AbilityInputID))
            {
                if (const ULLGameplayAbility* DefaultGA =
                    Cast<ULLGameplayAbility>(AbilityEntry.AbilityClass->GetDefaultObject()))
                {
                    if (ALLPlayerController* PC = Cast<ALLPlayerController>(GetController()))
                    {
                        FAbilitySlotViewData Data;
                        Data.Slot = AbilityEntry.AbilityInputID;
                        Data.Icon = DefaultGA->AbilityIcon;
                        Data.DisplayName = DefaultGA->AbilityName;
                        Data.Cooldown = DefaultGA->GetCooldownDuration();

                        PC->SetAbilitySlotData(Data);
                    }
                }
            }
        }

        // Effects
        for (const TSubclassOf<UGameplayEffect>& GEClass : CharacterConfig->StartupGameplayEffects)
        {
            if (GEClass)
            {
                AbilitySystemComponent->ApplyGameplayEffectToSelf(GEClass.GetDefaultObject(), 1.0f,
                                                                  AbilitySystemComponent->MakeEffectContext());
            }
        }
    }

    if (GroundMarkerPlane && GroundMarkerPlane->GetMaterial(0))
    {
        ReactionColorMaterialID = GroundMarkerPlane->CreateAndSetMaterialInstanceDynamic(0);
    }

    if (AbilitySystemComponent)
    {
        // Listen for reaction tag changes.
        ReactionFriendlyHandle = AbilitySystemComponent->RegisterGameplayTagEvent(
                                                           FLastLawGameplayTags::Get().Character_Reaction_Friendly,
                                                           EGameplayTagEventType::NewOrRemoved)
                                                       .AddUObject(this, &ThisClass::OnReactionTagChanged);

        ReactionEnemyHandle = AbilitySystemComponent->RegisterGameplayTagEvent(
                                                        FLastLawGameplayTags::Get().Character_Reaction_Hostile,
                                                        EGameplayTagEventType::NewOrRemoved)
                                                    .AddUObject(this, &ThisClass::OnReactionTagChanged);

        ReactionNeutralHandle = AbilitySystemComponent->RegisterGameplayTagEvent(
                                                          FLastLawGameplayTags::Get().Character_Reaction_Neutral,
                                                          EGameplayTagEventType::NewOrRemoved)
                                                      .AddUObject(this, &ThisClass::OnReactionTagChanged);

        ApplyReactionColor(ResolveReactionFromASC());
    }
}

void ALLCharacterBase::HandleHealthChanged(AActor* InstigatorASC, AActor* CauserASC,
                                           const FGameplayEffectSpec* EffectSpec, float Magnitude, float OldHealth,
                                           float NewHealth)
{
    if (Magnitude > 0.0f)
    {
        // Damage
        if (HitReactMontage)
        {
            if (UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance())
            {
                if (!AnimInstance->Montage_IsPlaying(HitReactMontage))
                {
                    AnimInstance->Montage_Play(HitReactMontage, 1.0f);
                }
            }
        }
    }
    else if (Magnitude < 0.0f)
    {
        // Healing
    }
    else // Magnitude == 0.0f
    {
        // No healing, No damage.
    }

    // Emit signal, e.g., for systems such as HUD, health bars, ...
    Execute_OnHealthChanged(this, OldHealth, NewHealth, NewHealth - OldHealth, InstigatorASC, CauserASC);
}

void ALLCharacterBase::HandleOutOfHealth(AActor* InstigatorASC, AActor* CauserASC,
                                         const FGameplayEffectSpec* EffectSpec, float Magnitude, float OldHealth,
                                         float NewHealth)
{
    if (AbilitySystemComponent)
    {
        AbilitySystemComponent->CancelAllAbilities();
    }

    AbilitySystemComponent->AddLooseGameplayTag(FLastLawGameplayTags::Get().State_Dead);

    GetCharacterMovement()->DisableMovement();
    GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    if (DeathMontage)
    {
        PlayAnimMontage(DeathMontage);
    }

    Execute_OnOutOfHealth(this);
}

void ALLCharacterBase::HandleMovementSpeedChanged(AActor* InstigatorASC, AActor* CauserASC,
                                                  const FGameplayEffectSpec* EffectSpec, float Magnitude,
                                                  float OldMovementSpeed, float NewMovementSpeed)
{
    // UE_LOG(LogGameplayTags, Log, TEXT("ALLCharacterBase :: HandleMovementSpeedChanged"));
    // UE_LOG(LogGameplayTags, Log, TEXT("old: %f, new: %f"), OldMovementSpeed, NewMovementSpeed);
    GetCharacterMovement()->MaxWalkSpeed = NewMovementSpeed;
}

void ALLCharacterBase::OnMoveSpeedAttributeChanged(const FOnAttributeChangeData& OnAttributeChangeData)
{
    // UE_LOG(LogGameplayTags, Log, TEXT("ALLCharacterBase :: OnMoveSpeedAttributeChanged"));
    // UE_LOG(LogGameplayTags, Log, TEXT("old: %f, new: %f"), OnAttributeChangeData.OldValue,
    //        OnAttributeChangeData.NewValue);
    GetCharacterMovement()->MaxWalkSpeed = OnAttributeChangeData.NewValue;
}

void ALLCharacterBase::OnDeathMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
    if (!bInterrupted)
    {
        Destroy();
    }
}

void ALLCharacterBase::HandleItemEquipped(const FGameplayTag& SlotTag, const FInventoryItemInstance& ItemInstance)
{
    if (AActor* EquippedItem = EquippedItems.FindRef(SlotTag))
    {
        if (EquippedItem->GetClass()->ImplementsInterface(UEquippableItemInterface::StaticClass()))
        {
            IEquippableItemInterface::Execute_UnequipFromCharacter(EquippedItem);
        }

        EquippedItem->Destroy();
        EquippedItems.Remove(SlotTag);
        EquippedItemsData.Remove(SlotTag);
    }

    if (ItemInstance.IsEmpty())
    {
        UE_LOG(LogLLCharacterBase, Warning, TEXT("ItemInstance is empty."));
        return;
    }

    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = this;
    SpawnParams.Instigator = GetInstigator();

    AActor* NewItemEquipped = GetWorld()->SpawnActor<AActor>(
        ItemInstance.ItemData->ItemActorClass, FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);

    if (!NewItemEquipped)
    {
        UE_LOG(LogLLCharacterBase, Warning, TEXT("Failed to spawn item actor."));
        return;
    }

    if (NewItemEquipped->GetClass()->ImplementsInterface(UEquippableItemInterface::StaticClass()))
    {
        IEquippableItemInterface::Execute_EquipToCharacter(NewItemEquipped, this, SlotTag);
        EquippedItems.Add(SlotTag, NewItemEquipped);
        EquippedItemsData.Add(SlotTag, ItemInstance.ItemData);
    }
    else
    {
        UE_LOG(LogLLCharacterBase, Warning, TEXT("Equipped actor does not implement IEquippableActorInterface.."));
        NewItemEquipped->Destroy();
    }
}

float ALLCharacterBase::GetHealthFromAttributeSet() const
{
    if (!CharacterAttributes)
    {
        return 0.0f;
    }

    return CharacterAttributes->GetHealth();
}

float ALLCharacterBase::GetMaxHealthFromAttributeSet() const
{
    if (!CharacterAttributes)
    {
        return 0.0f;
    }

    return CharacterAttributes->GetMaxHealth();
}

void ALLCharacterBase::OnReactionTagChanged(FGameplayTag ChangedTag, int32 NewCount)
{
    ApplyReactionColor(ResolveReactionFromASC());
}

ECharacterReaction ALLCharacterBase::ResolveReactionFromASC() const
{
    if (!AbilitySystemComponent)
    {
        return ECharacterReaction::Neutral;
    }

    FGameplayTagContainer OwnedTags;
    AbilitySystemComponent->GetOwnedGameplayTags(OwnedTags);

    if (OwnedTags.HasTag(FLastLawGameplayTags::Get().Character_Reaction_Neutral)) return ECharacterReaction::Neutral;
    if (OwnedTags.HasTag(FLastLawGameplayTags::Get().Character_Reaction_Friendly)) return ECharacterReaction::Friendly;
    if (OwnedTags.HasTag(FLastLawGameplayTags::Get().Character_Reaction_Hostile)) return ECharacterReaction::Enemy;

    return ECharacterReaction::Neutral;
}

void ALLCharacterBase::ApplyReactionColor(ECharacterReaction CharacterReaction)
{
    if (ReactionColorMaterialID)
    {
        const FName ColorParam(TEXT("ReactionColor"));
        const FLinearColor StartColor =
            ReactionColorData
                ? ReactionColorData->GetColorForReaction(CharacterReaction)
                : FLinearColor::Gray;

        ReactionColorMaterialID->SetVectorParameterValue(ColorParam, StartColor);
    }
}