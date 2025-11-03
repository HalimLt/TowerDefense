// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <string>

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DA_Tourelle.generated.h"

/**
 * 
 */
UCLASS()
class TOWERDEFENSE_API UDA_Tourelle : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	
	UPROPERTY(EditAnywhere)
	FString Name;

	UPROPERTY(EditAnywhere)
	float Lvl;

	UPROPERTY(EditAnywhere)
	float BuildPrice;
	
	UPROPERTY(EditAnywhere)
	UStaticMesh* WeaponStaticMesh;

	UPROPERTY(EditAnywhere)
	UStaticMesh* BulletStaticMesh;

	UPROPERTY(EditAnywhere)
	float Range;

	UPROPERTY(EditAnywhere)
	float Damage;

	UPROPERTY(EditAnywhere)
	float FireRate;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<class AProjectile> ProjectileClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDA_Tourelle* NextTourelleDataAsset;
	
};
