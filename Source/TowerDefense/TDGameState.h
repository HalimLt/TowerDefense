#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "TDGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnIntChanged, int32, NewValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnWaveChanged, int32, Current, int32, Total);

// TDGameState.h
UCLASS()
class TOWERDEFENSE_API ATDGameState : public AGameStateBase
{
	GENERATED_BODY()
public:
	ATDGameState();

	UPROPERTY(BlueprintReadOnly, Category="HUD")
	int32 Lives = 10;

	UPROPERTY(BlueprintReadOnly, Category="HUD")
	int32 Gold = 0;

	UPROPERTY(BlueprintReadOnly, Category="HUD")
	int32 CurrentWave = 0;

	UPROPERTY(BlueprintReadOnly, Category="HUD")
	int32 TotalWaves = 0;

	UPROPERTY(BlueprintAssignable) FOnIntChanged   OnLivesChanged;
	UPROPERTY(BlueprintAssignable) FOnIntChanged   OnGoldChanged;
	UPROPERTY(BlueprintAssignable) FOnWaveChanged  OnWaveChanged;

	UFUNCTION(BlueprintCallable) void SetTotalWaves(int32 V);
	UFUNCTION(BlueprintCallable) void SetCurrentWave(int32 V);
	UFUNCTION(BlueprintCallable) void AddGold(int32 Delta);
	UFUNCTION(BlueprintCallable) void AddLives(int32 Delta);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
