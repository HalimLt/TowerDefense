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
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy")
	float MaxHealth = 10.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy")
	float MovementSpeed = 150.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy")
	USkeletalMesh* EnemyMesh = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy")
	UMaterialInterface* EnemyMaterial = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy")
	UAnimSequence* MovementAnimation = nullptr;

	UPROPERTY(EditAnywhere, Category="Reward")
	int32 GoldReward = 5;
};
