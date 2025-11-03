#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TowerDefenseCharacter.generated.h"

class UDA_Ennemy;

// 🔔 Déclare un delegate dynamique (visible/Bindable en BP)
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChanged, float, Current, float, Max);

UCLASS()
class TOWERDEFENSE_API ATowerDefenseCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ATowerDefenseCharacter();

	UFUNCTION(BlueprintCallable, Category="Enemy")
	void Initialize(class UDA_Ennemy* EnemyDataAsset);

	// --- Santé (exposées à l’UI / BP) ---
	UPROPERTY(BlueprintReadOnly, Category="Enemy|Health")
	float MaxHealth = 100.f;

	UPROPERTY(BlueprintReadOnly, Category="Enemy|Health")
	float CurrentHealth = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Reward")
	int32 GoldOnDeath = 0;  // rempli depuis le DA

	// 🔔 Delegate broadcasté à chaque changement
	UPROPERTY(BlueprintAssignable, Category="Health")
	FOnHealthChanged OnHealthChanged;

	// API santé
	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
							 AController* EventInstigator, AActor* DamageCauser) override;
	UFUNCTION(BlueprintCallable) void SetHealth(float NewValue);
	UFUNCTION(BlueprintCallable) void ReachGoal(); 

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	UPROPERTY() UDA_Ennemy* CachedDA = nullptr;
};

	


