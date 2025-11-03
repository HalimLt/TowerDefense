// WaveSpawnerBase.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Wave.h"
#include "TDGameState.h"
#include "WaveSpawnerBase.generated.h"


class ATowerDefenseCharacter;
class UDA_Ennemy;

UCLASS(Blueprintable)
class AWaveSpawnerBase : public AActor
{
    GENERATED_BODY()

public:
    AWaveSpawnerBase();

    // --- Réglages exposés ---
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Waves")
    UDataTable* WaveTable = nullptr;

    // BP d'ennemi (hérite d'ATowerDefenseCharacter et possède Initialize)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Waves")
    TSubclassOf<ATowerDefenseCharacter> EnemyClass;

    // Auto-fill des noms de rows depuis la DataTable
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Waves")
    bool bAutoFillRowNames = true;

    // Ordre des vagues (utilisé si bAutoFillRowNames=false)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Waves", meta=(EditCondition="!bAutoFillRowNames"))
    TArray<FName> WaveRowNames;

    // Points de spawn (optionnels)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Waves", meta=(AllowedClasses="TargetPoint"))
    TArray<AActor*> SpawnPoints;


    // Si pas de points : rayon aléatoire autour du spawner
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Waves", meta=(ClampMin="0.0"))
    float FallbackSpawnRadius = 0.f;

    // Délai entre vagues quand on n'attend pas le clear
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Waves", meta=(ClampMin="0.0"))
    float InterWaveDelay = 3.f;

    // Attendre la mort de tous les ennemis avant la prochaine vague
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Waves")
    bool bWaitUntilCleared = true;

    // --- API BP ---
    UFUNCTION(BlueprintCallable, Category="Waves")
    bool StartAllWavesFromIndex(int32 StartIndex = 0);

    UFUNCTION(BlueprintCallable, Category="Waves")
    bool StartWaveByName(FName RowName);

    UFUNCTION(BlueprintCallable, Category="Waves")
    void Stop();

    UFUNCTION(BlueprintCallable, Category="Waves")
    void RebuildWaveRowNamesFromTable(bool bSortByNumericSuffix = true);

    // --- Events BP ---
    UFUNCTION(BlueprintImplementableEvent, Category="Waves")
    void OnWaveStarted(FName RowName, int32 WaveIndex);

    UFUNCTION(BlueprintImplementableEvent, Category="Waves")
    void OnWaveFinished(FName RowName, int32 WaveIndex);

    UFUNCTION(BlueprintImplementableEvent, Category="Waves")
    void OnAllWavesFinished();

protected:
    virtual void BeginPlay() override;

#if WITH_EDITOR
    virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

private:
    // État courant
    const FWave* ActiveWave = nullptr;
    FName ActiveWaveName;
    int32 CurrentWaveIndex = INDEX_NONE;

    // File d’ennemis à spawn (déroulée depuis FWave::Entries)
    TArray<UDA_Ennemy*> PendingEnemies;
    int32 PendingIndex = 0;

    int32 SpawnedCount = 0;
    int32 AliveCount   = 0;

    double WaveStartTime = 0.0;

    FTimerHandle SpawnTimerHandle;
    FTimerHandle InterWaveTimerHandle;

    // Impl
    void AdvanceToNextWave();
    void ScheduleNextSpawn();
    void SpawnNext();
    float ComputeInterval() const;
    FTransform BuildSpawnTransform() const;
    UDA_Ennemy* PickNextEnemyDA();

    UFUNCTION()
    void HandleEnemyDestroyed(AActor* DestroyedActor);
};
