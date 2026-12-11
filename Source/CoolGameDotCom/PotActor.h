#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PotActor.generated.h"

class UStaticMeshComponent;
class UHealthComponent;
class UNiagaraSystem;
class USoundBase;

UCLASS()
class COOLGAMEDOTCOM_API APotActor : public AActor
{
	GENERATED_BODY()

public:
	APotActor();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* PotMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UHealthComponent* HealthComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effects")
	UNiagaraSystem* BreakVFX;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Effects")
	USoundBase* BreakSound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loot")
	TSubclassOf<AActor> CoinClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loot")
	FVector CoinSpawnOffset = FVector(0.f, 0.f, 30.f);

private:
	UFUNCTION()
	void HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const class UDamageType* DamageType, class AController* InstigatedBy, AActor* DamageCauser);

	void ShatterPot();
};
