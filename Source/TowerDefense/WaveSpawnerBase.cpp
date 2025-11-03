// WaveSpawnerBase.cpp
#include "WaveSpawnerBase.h"
#include "TowerDefenseCharacter.h"
#include "Engine/DataTable.h"
#include "Kismet/GameplayStatics.h"
#include "NavigationSystem.h"
#include "TimerManager.h"
#include "DA_Ennemy.h"

AWaveSpawnerBase::AWaveSpawnerBase()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AWaveSpawnerBase::BeginPlay()
{
    Super::BeginPlay();
    if (bAutoFillRowNames)
    {
        RebuildWaveRowNamesFromTable(true);
    }
}

#if WITH_EDITOR
void AWaveSpawnerBase::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
    Super::PostEditChangeProperty(PropertyChangedEvent);

    const FName PropName = PropertyChangedEvent.GetPropertyName();
    if (PropName == GET_MEMBER_NAME_CHECKED(AWaveSpawnerBase, WaveTable)
     || PropName == GET_MEMBER_NAME_CHECKED(AWaveSpawnerBase, bAutoFillRowNames))
    {
        if (bAutoFillRowNames)
        {
            RebuildWaveRowNamesFromTable(true);
        }
    }
}
#endif

void AWaveSpawnerBase::RebuildWaveRowNamesFromTable(bool bSortByNumericSuffix)
{
    if (!WaveTable)
    {
        WaveRowNames.Reset();
        return;
    }

    WaveRowNames = WaveTable->GetRowNames();

    if (bSortByNumericSuffix)
    {
        auto ExtractIndex = [](const FName& N)->int32
        {
            const FString S = N.ToString();
            int32 i = S.Len()-1;
            while (i >= 0 && FChar::IsDigit(S[i])) { --i; }
            if (i == S.Len()-1) return MAX_int32; // pas de suffixe
            const FString NumStr = S.Mid(i+1);
            return NumStr.IsEmpty() ? MAX_int32 : FCString::Atoi(*NumStr);
        };

        WaveRowNames.Sort([&](const FName& A, const FName& B)
        {
            const int32 IA = ExtractIndex(A);
            const int32 IB = ExtractIndex(B);
            if (IA == MAX_int32 || IB == MAX_int32) return A.LexicalLess(B);
            return IA < IB;
        });
    }
}

bool AWaveSpawnerBase::StartAllWavesFromIndex(int32 StartIndex)
{
    if (!WaveTable)
    {
        UE_LOG(LogTemp, Error, TEXT("WaveSpawner: WaveTable is null"));
        return false;
    }
    if (!EnemyClass)
    {
        UE_LOG(LogTemp, Error, TEXT("WaveSpawner: EnemyClass is null"));
        return false;
    }

    if (bAutoFillRowNames || WaveRowNames.Num() == 0)
    {
        RebuildWaveRowNamesFromTable(true);
    }
    if (WaveRowNames.Num() == 0)
    {
        UE_LOG(LogTemp, Error, TEXT("WaveSpawner: no rows found in DataTable"));
        return false;
    }

    GetWorldTimerManager().ClearTimer(SpawnTimerHandle);
    GetWorldTimerManager().ClearTimer(InterWaveTimerHandle);

    CurrentWaveIndex = FMath::Clamp(StartIndex, 0, WaveRowNames.Num()-1);
    AdvanceToNextWave();
    return true;
}

bool AWaveSpawnerBase::StartWaveByName(FName RowName)
{
    if (!WaveTable)
    {
        UE_LOG(LogTemp, Error, TEXT("WaveSpawner: WaveTable is null"));
        return false;
    }

    ActiveWave = WaveTable->FindRow<FWave>(RowName, TEXT("StartWave"));
    if (!ActiveWave)
    {
        UE_LOG(LogTemp, Error, TEXT("WaveSpawner: Row '%s' not found"), *RowName.ToString());
        return false;
    }

    // Mode one-shot (pas de chaîne de vagues)
    ActiveWaveName   = RowName;
    CurrentWaveIndex = INDEX_NONE;

    PendingEnemies.Reset();
    PendingIndex = 0;
    SpawnedCount = 0;
    AliveCount   = 0;

    for (const FWaveEntry& E : ActiveWave->Entries)
    {
        if (E.Enemy && E.Count > 0)
        {
            for (int32 i=0; i<E.Count; ++i)
                PendingEnemies.Add(E.Enemy);
        }
    }

    WaveStartTime = UGameplayStatics::GetTimeSeconds(this);
    OnWaveStarted(RowName, CurrentWaveIndex);

    if (PendingEnemies.Num() == 0)
    {
        OnWaveFinished(RowName, CurrentWaveIndex);
        ActiveWave = nullptr; ActiveWaveName = NAME_None;
        return true;
    }

    ScheduleNextSpawn();
    return true;
}

void AWaveSpawnerBase::Stop()
{
    GetWorldTimerManager().ClearAllTimersForObject(this);
    ActiveWave = nullptr; ActiveWaveName = NAME_None;
    CurrentWaveIndex = INDEX_NONE;
    PendingEnemies.Reset(); PendingIndex = 0;
    SpawnedCount = 0; AliveCount = 0;
}

void AWaveSpawnerBase::AdvanceToNextWave()
{
    GetWorldTimerManager().ClearTimer(SpawnTimerHandle);

    if (CurrentWaveIndex < 0 || CurrentWaveIndex >= WaveRowNames.Num())
    {
        OnAllWavesFinished();
        return;
    }

    const FName RowName = WaveRowNames[CurrentWaveIndex];
    ActiveWave = WaveTable->FindRow<FWave>(RowName, TEXT("AdvanceToNextWave"));
    if (!ActiveWave)
    {
        UE_LOG(LogTemp, Error, TEXT("WaveSpawner: Row '%s' not found"), *RowName.ToString());
        ++CurrentWaveIndex;
        AdvanceToNextWave();
        return;
    }

    ActiveWaveName = RowName;

    PendingEnemies.Reset();
    PendingIndex = 0;
    SpawnedCount = 0;
    AliveCount   = 0;

    for (const FWaveEntry& E : ActiveWave->Entries)
    {
        if (E.Enemy && E.Count > 0)
        {
            for (int32 i=0; i<E.Count; ++i)
                PendingEnemies.Add(E.Enemy);
        }
    }

    WaveStartTime = UGameplayStatics::GetTimeSeconds(this);
    OnWaveStarted(ActiveWaveName, CurrentWaveIndex);

    if (PendingEnemies.Num() == 0)
    {
        OnWaveFinished(ActiveWaveName, CurrentWaveIndex);
        ++CurrentWaveIndex;
        AdvanceToNextWave();
        return;
    }

    ScheduleNextSpawn();
}

void AWaveSpawnerBase::ScheduleNextSpawn()
{
    const float Interval = ComputeInterval();
    GetWorldTimerManager().SetTimer(SpawnTimerHandle, this, &AWaveSpawnerBase::SpawnNext, Interval, false);
}

float AWaveSpawnerBase::ComputeInterval() const
{
    if (!ActiveWave) return 0.5f;

    if (ActiveWave->SpawnIntervalCurve)
    {
        const float t = (float)(UGameplayStatics::GetTimeSeconds(this) - WaveStartTime);
        return FMath::Max(ActiveWave->SpawnIntervalCurve->GetFloatValue(t), 0.01f);
    }
    return FMath::Max(ActiveWave->DefaultSpawnInterval, 0.1f);
}

FTransform AWaveSpawnerBase::BuildSpawnTransform() const
{
    // 1) Points de spawn prédéfinis
    if (SpawnPoints.Num() > 0)
    {
        if (AActor* P = SpawnPoints[FMath::RandRange(0, SpawnPoints.Num()-1)])
            return P->GetActorTransform();
    }

    // 2) Autour du spawner
    FVector Origin = GetActorLocation();
    if (FallbackSpawnRadius > 0.f)
        Origin += FMath::VRand() * FallbackSpawnRadius;

    // 3) Projeter sur le NavMesh si possible
    if (const UNavigationSystemV1* Nav = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld()))
    {
        FNavLocation Out;
        if (Nav->ProjectPointToNavigation(Origin, Out, FVector(300.f)))
            return FTransform(GetActorRotation(), Out.Location);
    }

    return FTransform(GetActorRotation(), Origin);
}

UDA_Ennemy* AWaveSpawnerBase::PickNextEnemyDA()
{
    if (PendingIndex >= PendingEnemies.Num())
        return nullptr;
    return PendingEnemies[PendingIndex++];
}

void AWaveSpawnerBase::HandleEnemyDestroyed(AActor* /*DestroyedActor*/)
{
    AliveCount = FMath::Max(0, AliveCount - 1);

    // La vague est "cleared" quand tout est mort ET que tout a été spawné
    const bool bWaveCleared = (AliveCount == 0 && SpawnedCount >= PendingEnemies.Num());
    if (!bWaveCleared)
        return;

    // ➜ Cas 1 : on attend la fin (bWaitUntilCleared = true)
    if (bWaitUntilCleared)
    {
        OnWaveFinished(ActiveWaveName, CurrentWaveIndex);

        if (CurrentWaveIndex != INDEX_NONE) // mode campagne
        {
            ++CurrentWaveIndex;

            // ⏳ Attendre InterWaveDelay APRÈS le clear
            GetWorldTimerManager().SetTimer(
                InterWaveTimerHandle,
                [this]() { AdvanceToNextWave(); },
                InterWaveDelay, false);
        }
        else
        {
            // one-shot
            ActiveWave = nullptr;
            ActiveWaveName = NAME_None;
        }
        return;
    }

    // ➜ Cas 2 : on n’attend PAS la fin (bWaitUntilCleared = false)
    // Ne rien faire ici : SpawnNext() a déjà géré OnWaveFinished + timer
}




void AWaveSpawnerBase::SpawnNext()
{
    if (!ActiveWave) return;


    // Fin du spawn pour la vague ?
    if (SpawnedCount >= PendingEnemies.Num())
    {
        if (!bWaitUntilCleared)
        {
            OnWaveFinished(ActiveWaveName, CurrentWaveIndex);

            if (CurrentWaveIndex != INDEX_NONE)
            {
                ++CurrentWaveIndex;
                GetWorldTimerManager().SetTimer(
                    InterWaveTimerHandle,
                    [this]() { AdvanceToNextWave(); },
                    InterWaveDelay, false);
            }
            else
            {
                ActiveWave = nullptr;
                ActiveWaveName = NAME_None;
            }
        }
        return;
    }

    if (!EnemyClass)
    {
        UE_LOG(LogTemp, Error, TEXT("WaveSpawner: EnemyClass is null"));
        return;
    }

    UDA_Ennemy* DA = PickNextEnemyDA();
    if (!DA)
    {
        ++SpawnedCount;
        ScheduleNextSpawn();
        return;
    }

    const FTransform TM = BuildSpawnTransform();

    ATowerDefenseCharacter* Enemy = GetWorld()->SpawnActorDeferred<ATowerDefenseCharacter>(
        EnemyClass, TM, this, nullptr, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);

    if (Enemy)
    {
        UGameplayStatics::FinishSpawningActor(Enemy, TM);
        Enemy->Initialize(DA);
        Enemy->OnDestroyed.AddDynamic(this, &AWaveSpawnerBase::HandleEnemyDestroyed);
        ++AliveCount;
    }

    ++SpawnedCount;
    ScheduleNextSpawn();
}


