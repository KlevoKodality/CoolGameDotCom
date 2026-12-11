#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AGiftBoxActor.generated.h"

class UStaticMeshComponent;
class UHealthComponent;
class UNiagaraSystem;
class USoundBase;
class UTexture2D;

UCLASS()
class COOLGAMEDOTCOM_API AGiftBoxActor : public AActor
{
	GENERATED_BODY()

public:
	AGiftBoxActor();

	// Текстура конкретного подарка (выбирается прямо на сцене в панели Details)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gift Appearance")
	UTexture2D* BoxTexture = nullptr;

protected:
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;

	// Меш подарочной коробки
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* GiftMesh;

	// Компонент здоровья (1 HP)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UHealthComponent* HealthComponent;

	// Эффект конфетти и блесток (Niagara)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Gift Effects")
	UNiagaraSystem* ConfettiVFX;

	// Звук хлопушки / открытия подарка
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Gift Effects")
	USoundBase* OpenSound;

	// Класс монетки для спавна
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Gift Loot")
	TSubclassOf<AActor> CoinClass;

	// Количество выпадающих монеток (по умолчанию 1, но можно поставить больше)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Gift Loot", meta = (ClampMin = "1"))
	int32 CoinsCount = 1;

	// Высота и разброс спавна монеток
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Gift Loot")
	FVector CoinSpawnOffset = FVector(0.f, 0.f, 35.f);

private:
	bool bIsOpened = false;

	UFUNCTION()
	void HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const class UDamageType* DamageType, class AController* InstigatedBy, AActor* DamageCauser);

	void OpenGiftBox();
};
