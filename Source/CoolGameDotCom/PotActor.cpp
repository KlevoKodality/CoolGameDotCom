#include "PotActor.h"
#include "Components/StaticMeshComponent.h"
#include "HealthComponent.h" // Проверьте правильность пути до вашего файла
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"

APotActor::APotActor()
{
	PrimaryActorTick.bCanEverTick = false;

	PotMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PotMesh"));
	RootComponent = PotMesh;
	PotMesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	PotMesh->SetGenerateOverlapEvents(true);

	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
}

void APotActor::BeginPlay()
{
	Super::BeginPlay();

	if (HealthComponent)
	{
		// Адаптируйте эти две строки под названия ваших функций в UHealthComponent
		HealthComponent->SetMaxHealth(1.0f);
		HealthComponent->SetCurrentHealth(1.0f);
	}

	OnTakeAnyDamage.AddDynamic(this, &APotActor::HandleTakeAnyDamage);
}

void APotActor::HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	if (Damage <= 0.0f || !HealthComponent) return;

	// Вычитаем здоровье (замените на ваши методы, если нужно)
	float NewHealth = HealthComponent->GetCurrentHealth() - Damage;
	HealthComponent->SetCurrentHealth(NewHealth);

	if (NewHealth <= 0.0f)
	{
		ShatterPot();
	}
}

void APotActor::ShatterPot()
{
	const FVector SpawnLocation = GetActorLocation();

	if (BreakVFX)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), BreakVFX, SpawnLocation, GetActorRotation());
	}

	if (BreakSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, BreakSound, SpawnLocation);
	}

	if (CoinClass)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		GetWorld()->SpawnActor<AActor>(CoinClass, SpawnLocation + CoinSpawnOffset, FRotator::ZeroRotator, SpawnParams);
	}

	Destroy();
}
