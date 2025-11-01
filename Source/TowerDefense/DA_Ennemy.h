// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DA_Ennemy.generated.h"

/**
 * 
 */
// DA_Ennemy.h

UCLASS()
class TOWERDEFENSE_API UDA_Ennemy : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	float MaxHealth;

	UPROPERTY(EditAnywhere)
	float MovementSpeed;

	UPROPERTY(EditAnywhere)
	USkeletalMesh* EnemyMesh;

	UPROPERTY(EditAnywhere)
	UMaterialInterface* EnemyMaterial;

	// ✅ Ton animation principale (idle ou marche)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Animation")
	UAnimSequence* MovementAnimation;

	UPROPERTY(EditAnywhere)
	UCurveFloat* SpawnRateCurve;
};

