// TDGameState.cpp
#include "TDGameState.h"
#include "Net/UnrealNetwork.h"   // <-- needed for DOREPLIFETIME

ATDGameState::ATDGameState()
{
	// GameState replicates by default; nothing special needed here.
}

void ATDGameState::SetLives(int32 V)
{
	Lives = V;
}

void ATDGameState::AddResources(int32 Delta)
{
	Resources += Delta;
}

void ATDGameState::SetCurrentWave(int32 V)
{
	CurrentWave = V;
}

void ATDGameState::SetTotalWaves(int32 V)
{
	TotalWaves = V;
}

void ATDGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ATDGameState, Lives);
	DOREPLIFETIME(ATDGameState, Resources);
	DOREPLIFETIME(ATDGameState, CurrentWave);
	DOREPLIFETIME(ATDGameState, TotalWaves);
}
