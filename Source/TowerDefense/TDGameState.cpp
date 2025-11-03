#include "TDGameState.h"
#include "Net/UnrealNetwork.h"

ATDGameState::ATDGameState()
{
	// Activer la réplication du GameState (déjà true en général)
	bReplicates = true;
}

void ATDGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ATDGameState, Lives);
	DOREPLIFETIME(ATDGameState, Gold);
	DOREPLIFETIME(ATDGameState, CurrentWave);
	DOREPLIFETIME(ATDGameState, TotalWaves);
}


// -------------------- API (à appeler côté serveur) --------------------


void ATDGameState::SetTotalWaves(int32 V)
{
	V = FMath::Max(0, V);
	if (TotalWaves != V)
	{
		TotalWaves = V;
		OnWaveChanged.Broadcast(CurrentWave, TotalWaves);
	}
}

void ATDGameState::SetCurrentWave(int32 V)
{
	V = FMath::Clamp(V, 0, TotalWaves);
	if (CurrentWave != V)
	{
		CurrentWave = V;
		OnWaveChanged.Broadcast(CurrentWave, TotalWaves);
	}
}

void ATDGameState::AddGold(int32 Delta)
{
	const int32 NewGold = FMath::Max(0, Gold + Delta);
	if (NewGold != Gold)
	{
		Gold = NewGold;
		OnGoldChanged.Broadcast(Gold);
	}
}

void ATDGameState::AddLives(int32 Delta)
{
	const int32 NewLives = FMath::Clamp(Lives + Delta, 0, 9999);
	if (NewLives != Lives)
	{
		Lives = NewLives;
		OnLivesChanged.Broadcast(Lives);
	}
}

