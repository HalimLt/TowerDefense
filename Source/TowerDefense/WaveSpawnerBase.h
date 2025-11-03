// WaveSpawnerBase.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WaveSpawnerBase.generated.h"

class UDataTable;
class UCurveFloat;
class UNavigationSystemV1;
class UDA_Ennemy;
class ATowerDefenseCharacter;
class ATDGameState;

// Définis dans ton Wave.h (ne pas re-déclarer ici)
struct FWave;
struct FWaveEntry;

UCLASS(Blueprintable)
class TOWERDEFENSE_API AWaveSpawnerBase : public AActor
{
	GENERATED_BODY()

public:
	AWaveSpawnerBase();

	// --- Réglages ---
	UPROPERTY(EditAnywhere, Category="Waves")
	UDataTable* WaveTable = nullptr;

	/** Remplir automatiquement WaveRowNames depuis la DataTable */
	UPROPERTY(EditAnywhere, Category="Waves")
	bool bAutoFillRowNames = true;

	/** Classe de l’ennemi à instancier */
	UPROPERTY(EditAnywhere, Category="Waves")
	TSubclassOf<ATowerDefenseCharacter> EnemyClass;

	/** Points de spawn optionnels (sinon autour du spawner + NavMesh) */
	UPROPERTY(EditAnywhere, Category="Waves")
	TArray<AActor*> SpawnPoints;

	/** Si aucun SpawnPoint : rayon autour du spawner avant projection NavMesh */
	UPROPERTY(EditAnywhere, Category="Waves")
	float FallbackSpawnRadius = 0.f;

	/** Attendre que la vague soit nettoyée (tous les ennemis morts) avant d’enchaîner */
	UPROPERTY(EditAnywhere, Category="Flow")
	bool bWaitUntilCleared = true;

	/** Délai entre 2 vagues (quand on n’attend pas le clear) ou après clear si bWaitUntilCleared */
	UPROPERTY(EditAnywhere, Category="Flow", meta=(ClampMin=0))
	float InterWaveDelay = 2.f;

	/** Liste des lignes à jouer, si tu veux forcer un ordre (sinon auto) */
	UPROPERTY(EditAnywhere, Category="Waves", meta=(EditCondition="!bAutoFillRowNames"))
	TArray<FName> WaveRowNames;

	// --- API ---
	UFUNCTION(BlueprintCallable, Category="Waves")
	bool StartAllWavesFromIndex(int32 StartIndex = 0);

	UFUNCTION(BlueprintCallable, Category="Waves")
	bool StartWaveByName(FName RowName);

	UFUNCTION(BlueprintCallable, Category="Waves")
	void Stop();

	// Pour (re)construire la liste des lignes depuis la table
	UFUNCTION(CallInEditor, Category="Waves")
	void RebuildWaveRowNamesFromTable(bool bSortByNumericSuffix);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UI")
	TSubclassOf<UUserWidget> NextWaveWidgetClass;

	UUserWidget* NextWaveWidgetInstance;


protected:
	virtual void BeginPlay() override;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

	// --- Hooks Blueprint (optionnels) ---
	UFUNCTION(BlueprintImplementableEvent, Category="Waves")
	void OnWaveStarted(FName RowName, int32 WaveIndex);

	UFUNCTION(BlueprintImplementableEvent, Category="Waves")
	void OnWaveFinished(FName RowName, int32 WaveIndex);

	UFUNCTION(BlueprintImplementableEvent, Category="Waves")
	void OnAllWavesFinished();

	// --- Interne ---
	void AdvanceToNextWave();
	void ScheduleNextSpawn();
	void SpawnNext();

	float ComputeInterval() const;
	FTransform BuildSpawnTransform() const;
	UDA_Ennemy* PickNextEnemyDA();

	UFUNCTION()
	void HandleEnemyDestroyed(AActor* DestroyedActor);

protected:
	// Timers
	FTimerHandle SpawnTimerHandle;
	FTimerHandle InterWaveTimerHandle;

	// État
	const FWave* ActiveWave = nullptr;
	FName ActiveWaveName = NAME_None;

	// file d’attente de spawn pour la vague courante
	TArray<UDA_Ennemy*> PendingEnemies;
	int32 PendingIndex = 0;

	// compteurs
	int32 SpawnedCount = 0;
	int32 AliveCount = 0;

	// vague courante (index dans WaveRowNames, 0-based ; INDEX_NONE si one-shot StartWaveByName)
	int32 CurrentWaveIndex = INDEX_NONE;

	// temps du début de vague (pour les courbes)
	double WaveStartTime = 0.0;
};
