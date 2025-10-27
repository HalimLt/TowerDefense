// Fill out your copyright notice in the Description page of Project Settings.


#include "Tourelle.h"

// Sets default values
ATourelle::ATourelle()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ATourelle::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ATourelle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
void ATourelle::Initialize(UDA_Tourelle* TourelleDataAsset)
{
	if (!TourelleDataAsset)
	{
		UE_LOG(LogTemp, Error, TEXT("ATourelle: TourelleDataAsset is null"));
	}
	if (TourelleDataAsset->WeaponStaticMesh)
	{
		GetStat()->SetStaticMesh(TourelleDataAsset->WeaponStaticMesh);
	}
}


