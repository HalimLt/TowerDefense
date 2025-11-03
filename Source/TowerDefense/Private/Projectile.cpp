#include "Projectile.h"
#include "../TowerDefenseCharacter.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"

AProjectile::AProjectile()
{
	PrimaryActorTick.bCanEverTick = true;

	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjectileMesh"));
	RootComponent = ProjectileMesh;

	ProjectileMesh->SetNotifyRigidBodyCollision(true);
	ProjectileMesh->SetSimulatePhysics(false);
	ProjectileMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly); // ← CHANGEMENT ICI
	ProjectileMesh->SetCollisionObjectType(ECC_WorldDynamic); // ← IMPORTANT
	ProjectileMesh->SetCollisionResponseToAllChannels(ECR_Ignore); // ← Ignore tout par défaut
	ProjectileMesh->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap); // ← Overlap au lieu de Block
	ProjectileMesh->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block); // ← Bloquer les murs
	ProjectileMesh->SetGenerateOverlapEvents(true); // ← Activer les overlaps
    
	//ProjectileMesh->OnComponentHit.AddDynamic(this, &AProjectile::OnHit);
	// AJOUTEZ aussi un delegate pour les overlaps si nécessaire
	ProjectileMesh->OnComponentBeginOverlap.AddDynamic(this, &AProjectile::OnOverlap);

	MoveSpeed = 500.f;

	bUseArcTrajectory = false;
	ArcHeight = 100.f; // Hauteur maximale de l'arc
	TravelTime = 2.f;  // Temps total du trajet
	CurrentTime = 0.f;
}

void AProjectile::BeginPlay()
{
	Super::BeginPlay();
}

void AProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bUseArcTrajectory && TargetActor)
	{
		// NOUVEAU: Mouvement parabolique
		CurrentTime += DeltaTime;
		float Alpha = CurrentTime / TravelTime;
        
		if (Alpha <= 1.0f)
		{
			// Interpolation parabolique
			FVector CurrentLocation = FMath::Lerp(StartLocation, TargetLocation, Alpha);
			CurrentLocation.Z += ArcHeight * FMath::Sin(Alpha * PI); // Courbe sinus pour l'arc
            
			SetActorLocation(CurrentLocation);
            
			// Orientation vers la direction du mouvement
			FVector NewDirection = (CurrentLocation - GetActorLocation()).GetSafeNormal();
			if (!NewDirection.IsNearlyZero())
			{
				FRotator NewRotation = NewDirection.Rotation();
				ProjectileMesh->SetWorldRotation(NewRotation);
			}
		}
		else
		{
			// Arrivée à destination
			Destroy();
		}
	}
	else
	{
		// ANCIEN: Mouvement linéaire (pour les autres tours)
		FVector NewLocation = GetActorLocation() + MoveDirection * MoveSpeed * DeltaTime;
		SetActorLocation(NewLocation);
	}
}

void AProjectile::InitializeProjectile(float DamageAmount, UStaticMesh* Mesh, AActor* Target, FVector Direction, float Speed, bool bUseArc)
{
	Damage = DamageAmount;
	MoveDirection = Direction.GetSafeNormal();
	MoveSpeed = Speed;
	TargetActor = Target;

	bUseArcTrajectory = bUseArc;
    
	if (bUseArcTrajectory && TargetActor)
	{
		StartLocation = GetActorLocation();
		TargetLocation = TargetActor->GetActorLocation();
		TravelTime = FVector::Distance(StartLocation, TargetLocation) / Speed;
		CurrentTime = 0.f;
	}

	if (Mesh)
		ProjectileMesh->SetStaticMesh(Mesh);
    
	// Rotation seulement pour les projectiles linéaires
	if (!bUseArcTrajectory)
	{
		FRotator SpawnRotation = MoveDirection.Rotation();
		FRotator CorrectedRotation = SpawnRotation + FRotator(0.f, -90.f, 0.f);
		ProjectileMesh->SetWorldRotation(CorrectedRotation);
	}

}

void AProjectile::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
						   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
						   bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this && OtherActor == TargetActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("Enemy overlapped! Damage: %f"), Damage);
		// UGameplayStatics::ApplyDamage(OtherActor, Damage, nullptr, this, UDamageType::StaticClass());
		Destroy();
	}
}

void AProjectile::OnProjectileOverlap(UPrimitiveComponent* /*OverlappedComp*/,
									  AActor* OtherActor,
									  UPrimitiveComponent* /*OtherComp*/,
									  int32 /*OtherBodyIndex*/,
									  bool /*bFromSweep*/,
									  const FHitResult& /*SweepResult*/)
{
	if (OtherActor && OtherActor != this)
	{
		UGameplayStatics::ApplyDamage(
			OtherActor,             // cible
			Damage,                 // float membre de ton projectile
			GetInstigatorController(),
			this,                   // DamageCauser
			nullptr                 // DamageType
		);

		Destroy();
	}
}
