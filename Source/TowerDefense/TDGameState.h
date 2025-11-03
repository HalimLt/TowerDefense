// TDGameState.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"        // <-- needed for AGameStateBase
#include "TDGameState.generated.h"

UCLASS()
class TOWERDEFENSE_API ATDGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	ATDGameState();

	/** Values shown in HUD */
	UPROPERTY(BlueprintReadOnly, Replicated, Category="HUD")
	int32 Lives = 3;

	UPROPERTY(BlueprintReadOnly, Replicated, Category="HUD")
	int32 Resources = 0;

	UPROPERTY(BlueprintReadOnly, Replicated, Category="HUD")
	int32 CurrentWave = 0;

	UPROPERTY(BlueprintReadOnly, Replicated, Category="HUD")
	int32 TotalWaves = 0;

	/** Simple mutators (you can call these from C++ or BP) */
	UFUNCTION(BlueprintCallable) void SetLives(int32 V);
	UFUNCTION(BlueprintCallable) void AddResources(int32 Delta);
	UFUNCTION(BlueprintCallable) void SetCurrentWave(int32 V);
	UFUNCTION(BlueprintCallable) void SetTotalWaves(int32 V);

	/** Replication list */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
