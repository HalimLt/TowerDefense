#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Projectile.generated.h"

UCLASS()
class TOWERDEFENSE_API AProjectile : public AActor
{
	GENERATED_BODY()

public:
	AProjectile();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	void InitializeProjectile(float DamageAmount, UStaticMesh* Mesh,  AActor* Target, FVector Direction, float Speed,  bool bUseArc);
	
private:
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* ProjectileMesh;

	UPROPERTY(EditDefaultsOnly)
	float Damage;

	FVector MoveDirection;
	float MoveSpeed;

	bool bUseArcTrajectory;
	FVector StartLocation;
	FVector TargetLocation;
	float ArcHeight;
	float TravelTime;
	float CurrentTime;

	UPROPERTY(VisibleAnywhere)
	AActor* TargetActor;
	

	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
				   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
				   bool bFromSweep, const FHitResult& SweepResult);
};
