// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TowerDefenseCharacter.generated.h"

/**
 *  A controllable top-down perspective character
 */
UCLASS()
class ATowerDefenseCharacter : public ACharacter
{
	GENERATED_BODY()

private:



public:
	ATowerDefenseCharacter();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintCallable, Category="Enemy")
	void Initialize(UDA_Ennemy* EnemyDataAsset);


};

