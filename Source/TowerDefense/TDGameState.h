#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "TDGameState.generated.h"

UCLASS()
class TOWERDEFENSE_API ATDGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	ATDGameState();

	// Valeurs à afficher dans l'UI
	UPROPERTY(BlueprintReadOnly, Replicated, Category="HUD")
	int32 Lives;

	UPROPERTY(BlueprintReadOnly, Replicated, Category="HUD")
	int32 Resources;

	UPROPERTY(BlueprintReadOnly, Replicated, Category="HUD")
	int32 CurrentWave;

	UFUNCTION(BlueprintCallable) void SetLives(int32 V);
	UFUNCTION(BlueprintCallable) void AddResources(int32 Delta);
	UFUNCTION(BlueprintCallable) void SetCurrentWave(int32 V);

	// ⬇️ Déclaration seulement dans le .h
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
