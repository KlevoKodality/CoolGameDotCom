#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h" 

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChanged, float, CurrentHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnDamage, float, CurrentHealth, float, DamageTaken, bool, AreYouDead);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeath);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent), Blueprintable, BlueprintType)
class COOLGAMEDOTCOM_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHealthComponent();

	// События (диспетчеры)
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Health|Events")
	FOnHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Health|Events")
	FOnDeath OnDeath;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Health|Events")
	
	FOnDamage OnDamage;

	// Переменные здоровья
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health|Variables")
	float MaxHealth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health|Variables")
	float CurrentHealth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health|Variables")
	float DamageTaken;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health|Variables")

	bool AreYouDead;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void AnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser);

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};