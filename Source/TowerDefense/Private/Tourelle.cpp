// Fill out your copyright notice in the Description page of Project Settings.


#include "Tourelle.h"

#include "MaterialStatsCommon.h"
#include "NaniteSceneProxy.h"

// Sets default values
ATourelle::ATourelle()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>("StaticMesh");
	StaticMesh->SetupAttachment(RootComponent);

}

// Called when the game starts or when spawned
void ATourelle::BeginPlay()
{
	Super::BeginPlay();
	if (CurrentDataAsset)
	{
		Initialize(CurrentDataAsset);
	}
	
}

// Called every frame
void ATourelle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
void ATourelle::Initialize(UDA_Tourelle* InDataAsset)
{
	if (!InDataAsset) {UE_LOG(LogTemp, Error, TEXT("ATourelle: InDataAsset is null")); return;}
	
	CurrentDataAsset = InDataAsset;
	if (InDataAsset->WeaponStaticMesh)
	{
		StaticMesh->SetStaticMesh(CurrentDataAsset->WeaponStaticMesh);
	}
}


