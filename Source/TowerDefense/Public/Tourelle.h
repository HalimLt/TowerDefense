// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DA_Tourelle.h"
#include "Tourelle.generated.h"

UCLASS()
class TOWERDEFENSE_API ATourelle : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATourelle();

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* StaticMesh;

	UPROPERTY(EditAnywhere)
	UDA_Tourelle* CurrentDataAsset;

	UPROPERTY(EditAnywhere)
	UDA_Tourelle* NextTourelleDataAsset;

	UPROPERTY()
	TArray<AActor*> EnemiesInRange;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* CurrentTarget;
	
	UPROPERTY(VisibleAnywhere)
	class USphereComponent* DetectionSphere;
	
	void Initialize(UDA_Tourelle* InDataAsset);

	UFUNCTION()
	void OnDetectionBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	UFUNCTION()
	void OnDetectionEndOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	);
	void TryAcquireNewTarget();
	
	void Fire();
	void RotateToTarget(float DeltaTime);
	void TryFire();
	
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:
	FTimerHandle FireCooldownTimer;
	bool bCanFire = true;
};
