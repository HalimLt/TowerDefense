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
	
	void Initialize(UDA_Tourelle* InDataAsset);
	
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
