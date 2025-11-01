// Wave.h
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "DA_Ennemy.h"              // ton DataAsset
#include "Wave.generated.h"

// Une entrée = un type d'ennemi + combien en spawn
USTRUCT(BlueprintType)
struct FWaveEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDA_Ennemy* Enemy = nullptr;    // (tu peux passer en TSoftObjectPtr plus tard)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="0"))
	int32 Count = 0;
};

// Une row = une vague complète
USTRUCT(BlueprintType)
struct FWave : public FTableRowBase
{
	GENERATED_BODY()

	// Ex: [ {Grunt,10}, {Tank,2} ]
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FWaveEntry> Entries;

	// Cadence par défaut
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="0.0"))
	float DefaultSpawnInterval = 0.5f;

	// Optionnel : courbe d'intervalle (X=temps depuis début de vague, Y=intervalle en s)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCurveFloat* SpawnIntervalCurve = nullptr;
};
