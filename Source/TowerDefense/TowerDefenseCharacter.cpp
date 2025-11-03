// TowerDefenseCharacter.cpp
#include "TowerDefenseCharacter.h"
#include "DA_Ennemy.h"
#include "TDGameState.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

ATowerDefenseCharacter::ATowerDefenseCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ATowerDefenseCharacter::BeginPlay()
{
    Super::BeginPlay();

    // En cas d’instance placée à la main (ou si Initialize n’a pas été appelé),
    // on notifie l’UI de l’état initial.
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

void ATowerDefenseCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
}

void ATowerDefenseCharacter::Initialize(UDA_Ennemy* EnemyDataAsset)
{
    CachedDA = EnemyDataAsset;
    GoldOnDeath = CachedDA ? FMath::Max(0, CachedDA->GoldReward) : 0;

    if (!EnemyDataAsset)
    {
        UE_LOG(LogTemp, Error, TEXT("ATowerDefenseCharacter::Initialize: EnemyDataAsset is null"));
        return;
    }

    // Mesh + Mat
    if (USkeletalMeshComponent* MeshComp = GetMesh())
    {
        if (EnemyDataAsset->EnemyMesh)
            MeshComp->SetSkeletalMesh(EnemyDataAsset->EnemyMesh);

        if (EnemyDataAsset->EnemyMaterial)
            MeshComp->SetMaterial(0, EnemyDataAsset->EnemyMaterial);

        // --- Animation via UAnimSequence (boucle) ---
        if (EnemyDataAsset->MovementAnimation)
        {
            MeshComp->SetAnimationMode(EAnimationMode::AnimationSingleNode);
            MeshComp->PlayAnimation(EnemyDataAsset->MovementAnimation, /*bLoop=*/true);
            // (équivalent: MeshComp->SetAnimation(MovementAnimation); MeshComp->Play(true);)
        }
    }

    // Vitesse
    if (UCharacterMovementComponent* Move = GetCharacterMovement())
    {
        Move->MaxWalkSpeed = FMath::Max(0.f, EnemyDataAsset->MovementSpeed);
    }

    // Santé
    MaxHealth     = FMath::Max(1.f, EnemyDataAsset->MaxHealth);
    CurrentHealth = MaxHealth;
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

void ATowerDefenseCharacter::SetHealth(float NewValue)
{
    CurrentHealth = FMath::Clamp(NewValue, 0.f, MaxHealth);
    if (CurrentHealth <= 0.f)
    {
        // ajouter l’or UNIQUEMENT quand il meurt par dégâts (pas par goal)
        if (HasAuthority()) // safe même en solo
        {
            if (ATDGameState* GS = GetWorld()->GetGameState<ATDGameState>())
            {
                GS->AddGold(GoldOnDeath);
            }
        }
        Destroy();
    }
}

float ATowerDefenseCharacter::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
                                         AController* EventInstigator, AActor* DamageCauser)
{
    if (DamageAmount > 0.f)
    {
        SetHealth(CurrentHealth - DamageAmount);
    }
    return DamageAmount;
}

void ATowerDefenseCharacter::ReachGoal()
{
    // But atteint → retirer 1 vie, pas de gold
    if (ATDGameState* GS = GetWorld()->GetGameState<ATDGameState>())
    {
        GS->AddLives(-1);
    }
    Destroy();
}