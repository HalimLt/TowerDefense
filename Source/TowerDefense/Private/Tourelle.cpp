// Fill out your copyright notice in the Description page of Project Settings.

#include "Tourelle.h"
#include "Kismet/GameplayStatics.h"
#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"
#include "Projectile.h"
#include "Engine/World.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"

// Sets default values
ATourelle::ATourelle()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
    
    // 2. DetectionSphere AVANT le StaticMesh
    DetectionSphere = CreateDefaultSubobject<USphereComponent>("DetectionSphere");
    DetectionSphere->SetupAttachment(RootComponent);
    DetectionSphere->SetRelativeLocation(FVector::ZeroVector); // Position au centre
    
    // 3. StaticMesh ensuite
    StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>("StaticMesh");
    StaticMesh->SetupAttachment(RootComponent);
    
    // 4. WidgetComponent pour afficher le niveau (reste face à la caméra)
    LevelWidgetComponent = CreateDefaultSubobject<UWidgetComponent>("LevelWidgetComponent");
    LevelWidgetComponent->SetupAttachment(RootComponent);
    LevelWidgetComponent->SetRelativeLocation(FVector(0, 0, 120)); // Position au-dessus de la tourelle
    LevelWidgetComponent->SetDrawSize(FVector2D(100, 50));
    LevelWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen); // Important : reste face à l'écran
    LevelWidgetComponent->SetPivot(FVector2D(0.5f, 0.5f)); // Centrer le widget
    
    // Configuration collision
    DetectionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    DetectionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
    DetectionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    DetectionSphere->SetGenerateOverlapEvents(true);
}

// Called when the game starts or when spawned
void ATourelle::BeginPlay()
{
	Super::BeginPlay();
    
	// Debug du setup
	UE_LOG(LogTemp, Warning, TEXT("=== TOUR DEBUG ==="));
	UE_LOG(LogTemp, Warning, TEXT("Tour location: %s"), *GetActorLocation().ToString());
	UE_LOG(LogTemp, Warning, TEXT("DetectionSphere valid: %d"), IsValid(DetectionSphere));
    
	if (DetectionSphere)
	{
		UE_LOG(LogTemp, Warning, TEXT("Sphere radius: %f"), DetectionSphere->GetScaledSphereRadius());
		UE_LOG(LogTemp, Warning, TEXT("Sphere location: %s"), *DetectionSphere->GetComponentLocation().ToString());
		UE_LOG(LogTemp, Warning, TEXT("Collision enabled: %d"), DetectionSphere->GetCollisionEnabled() == ECollisionEnabled::QueryOnly);
	}
    
	if (CurrentDataAsset)
	{
		Initialize(CurrentDataAsset);
	}
    
	DetectionSphere->OnComponentBeginOverlap.AddDynamic(this, &ATourelle::OnDetectionBeginOverlap);
	DetectionSphere->OnComponentEndOverlap.AddDynamic(this, &ATourelle::OnDetectionEndOverlap);
}

// Called every frame
void ATourelle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (CurrentTarget)
	{
		RotateToTarget(DeltaTime);
		TryFire();
	}
}

void ATourelle::Initialize(UDA_Tourelle* InDataAsset)
{
	if (!InDataAsset) {UE_LOG(LogTemp, Error, TEXT("ATourelle: InDataAsset is null")); return;}
	
	CurrentDataAsset = InDataAsset;
	if (InDataAsset->WeaponStaticMesh)
	{
		StaticMesh->SetStaticMesh(CurrentDataAsset->WeaponStaticMesh);
	}

	if (InDataAsset->Range)
	{
		DetectionSphere->SetSphereRadius(InDataAsset->Range);
	}
	if (InDataAsset->NextTourelleDataAsset)
	{
		NextTourelleDataAsset = InDataAsset->NextTourelleDataAsset;
	}
	
	// Mettre à jour le texte du niveau
	UpdateLevelText();
}

void ATourelle::UpdateLevelText()
{
	if (LevelWidgetComponent && CurrentDataAsset)
	{
		// Créer un widget basique si pas déjà fait
		if (!LevelWidgetComponent->GetWidget())
		{
			// Charger le widget blueprint
			static TSubclassOf<UUserWidget> TextWidgetClass = LoadClass<UUserWidget>(nullptr, TEXT("/Game/LevelTextWidget.LevelTextWidget_C"));
			if (TextWidgetClass)
			{
				LevelWidgetComponent->SetWidgetClass(TextWidgetClass);
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("Failed to load LevelTextWidget class!"));
				// Créer un widget par défaut en cas d'échec
				LevelWidgetComponent->SetWidgetClass(UUserWidget::StaticClass());
			}
		}

		// Attendre que le widget soit créé
		if (LevelWidgetComponent->GetWidget())
		{
			FString LevelText = FString::Printf(TEXT("Niveau %.0f"), CurrentDataAsset->Lvl);
            
			// Trouver le TextBlock dans le widget
			UTextBlock* TextBlock = Cast<UTextBlock>(LevelWidgetComponent->GetWidget()->GetWidgetFromName(TEXT("LevelText")));
			if (TextBlock)
			{
				TextBlock->SetText(FText::FromString(LevelText));
				UE_LOG(LogTemp, Warning, TEXT("Level text updated to: %s"), *LevelText);
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("LevelText not found in widget!"));
			}
		}
	}
}

void ATourelle::OnDetectionBeginOverlap(UPrimitiveComponent* OverlappedComponent, 
	AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
	bool bFromSweep, const FHitResult& SweepResult)
{
    UE_LOG(LogTemp, Warning, TEXT("=== OVERLAP DETECTED ==="));
	if (!OtherActor || OtherActor == this) return;

	UE_LOG(LogTemp, Warning, TEXT("Overlap detected with: %s"), *OtherActor->GetName());
	UE_LOG(LogTemp, Warning, TEXT("Has Enemy tag: %d"), OtherActor->ActorHasTag("Enemy"));
    
	//if (OtherActor->ActorHasTag("Enemy"))
	//{
		EnemiesInRange.AddUnique(OtherActor);
		UE_LOG(LogTemp, Warning, TEXT("Enemy added to range. Total: %d"), EnemiesInRange.Num());
        
		if (!CurrentTarget)
		{
			CurrentTarget = OtherActor;
			UE_LOG(LogTemp, Warning, TEXT("New target acquired: %s"), *CurrentTarget->GetName());
		}
	//}
}

void ATourelle::OnDetectionEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!OtherActor) return;

	//if (OtherActor->ActorHasTag("Enemy"))
	//{
		EnemiesInRange.RemoveSingleSwap(OtherActor);
		if (CurrentTarget == OtherActor)
		{
			CurrentTarget = nullptr;
			TryAcquireNewTarget();
		}
	//}
}

void ATourelle::TryAcquireNewTarget()
{
	// Choisit un nouvel ennemi parmi la liste — ex : le premier, ou le plus proche
	if (EnemiesInRange.Num() > 0)
	{
		// Ex. : choisir le plus proche
		float BestDistSqr = FLT_MAX;
		AActor* Best = nullptr;
		FVector MyLoc = GetActorLocation();

		for (AActor* Enemy : EnemiesInRange)
		{
			if (!IsValid(Enemy)) continue;
			float DSq = FVector::DistSquared(MyLoc, Enemy->GetActorLocation());
			if (DSq < BestDistSqr)
			{
				BestDistSqr = DSq;
				Best = Enemy;
			}
		}

		CurrentTarget = Best;
	}
	else
	{
		CurrentTarget = nullptr;
	}
}

void ATourelle::TryFire()
{
	if (bCanFire && CurrentDataAsset && CurrentTarget)
	{
		Fire();
		bCanFire = false;

		GetWorld()->GetTimerManager().SetTimer(
			FireCooldownTimer,
			[this]() { bCanFire = true; },
			1.f / CurrentDataAsset->FireRate,
			false
		);
	}
}

void ATourelle::Fire()
{
	if (!CurrentDataAsset || !CurrentTarget || !CurrentDataAsset->ProjectileClass)
		return;

	UWorld* World = GetWorld();
	if (!World) return;

	FVector SpawnLocation = GetActorLocation() + FVector(0, 0, 50);
	FRotator SpawnRotation = (CurrentTarget->GetActorLocation() - GetActorLocation()).Rotation();
	FActorSpawnParameters Params;
	AProjectile* Projectile = GetWorld()->SpawnActor<AProjectile>(CurrentDataAsset->ProjectileClass, SpawnLocation, SpawnRotation, Params);

	if (Projectile)
	{
		FVector Direction = (CurrentTarget->GetActorLocation() - SpawnLocation).GetSafeNormal();
		if (CurrentDataAsset->Name == "Catapulte")
			Projectile->InitializeProjectile(CurrentDataAsset->Damage, CurrentDataAsset->BulletStaticMesh, CurrentTarget, Direction, 400.f, true);
		else
		{
			Projectile->InitializeProjectile(CurrentDataAsset->Damage, CurrentDataAsset->BulletStaticMesh, CurrentTarget, Direction, 400.f, false);
		}
	}
	
	/*if (CurrentDataAsset->Name == "TourelleDouble")
	{
		FVector Left = GetActorLocation() + FVector(0, -25, 50);
		FVector Right = GetActorLocation() + FVector(0, 25, 50);
		World->SpawnActor<AProjectile>(CurrentDataAsset->ProjectileClass, Left, SpawnRotation);
		World->SpawnActor<AProjectile>(CurrentDataAsset->ProjectileClass, Right, SpawnRotation);
	}
	else
	{
		World->SpawnActor<AProjectile>(CurrentDataAsset->ProjectileClass, SpawnLocation, SpawnRotation);
	}*/
}

void ATourelle::RotateToTarget(float DeltaTime)
{
	if (!CurrentTarget) return;

	FVector Direction = CurrentTarget->GetActorLocation() - GetActorLocation();
	FRotator TargetRot = Direction.Rotation();
	
	// Conserver uniquement le yaw (Z) de la rotation cible, garder pitch et roll actuels
	FRotator CurrentRot = GetActorRotation();
	TargetRot.Pitch = CurrentRot.Pitch;  // Garder le pitch actuel
	TargetRot.Roll = CurrentRot.Roll;    // Garder le roll actuel
	
	FRotator NewRot = FMath::RInterpTo(CurrentRot, TargetRot, DeltaTime, 5.0f);
	SetActorRotation(NewRot);
}