#include "TDGameState.h"
#include "Net/UnrealNetwork.h"   // ⬅️ indispensable pour DOREPLIFETIME

ATDGameState::ATDGameState()
{
	// GameStateBase réplique déjà, mais au cas où :
	bReplicates = true;

	Lives = 10;
	Resources = 0;
	CurrentWave = 0;
}

void ATDGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ATDGameState, Lives);
	DOREPLIFETIME(ATDGameState, Resources);
	DOREPLIFETIME(ATDGameState, CurrentWave);
}

void ATDGameState::SetLives(int32 V)
{
	Lives = FMath::Max(0, V);
}

void ATDGameState::AddResources(int32 Delta)
{
	Resources += Delta;
}

void ATDGameState::SetCurrentWave(int32 V)
{
	CurrentWave = FMath::Max(0, V);
}
