#include "AGiftBoxActor.h"
#include "Components/StaticMeshComponent.h"
#include "HealthComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/Texture2D.h"

AGiftBoxActor::AGiftBoxActor()
{
	PrimaryActorTick.bCanEverTick = false;
	SetCanBeDamaged(true);

	GiftMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GiftMesh"));
	RootComponent = GiftMesh;
	GiftMesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	GiftMesh->SetGenerateOverlapEvents(true);

	// Уменьшаем размер подарка по умолчанию (0.5 = в 2 раза меньше)
	GiftMesh->SetRelativeScale3D(FVector(0.5f));

	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
}

void AGiftBoxActor::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (GiftMesh && BoxTexture)
	{
		// Создаем динамический материал для 0-го слота меша и подставляем выбранную текстуру
		UMaterialInstanceDynamic* DynMaterial = GiftMesh->CreateAndSetMaterialInstanceDynamic(0);
		if (DynMaterial)
		{
			DynMaterial->SetTextureParameterValue(TEXT("BoxTexture"), BoxTexture);
		}
	}
}

void AGiftBoxActor::BeginPlay()
{
	Super::BeginPlay();

	if (HealthComponent)
	{
		HealthComponent->SetMaxHealth(1.0f);
		HealthComponent->SetCurrentHealth(1.0f);
	}

	OnTakeAnyDamage.AddDynamic(this, &AGiftBoxActor::HandleTakeAnyDamage);
}

void AGiftBoxActor::HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	if (bIsOpened || Damage <= 0.0f || !HealthComponent) return;

	float NewHealth = HealthComponent->GetCurrentHealth() - Damage;
	HealthComponent->SetCurrentHealth(NewHealth);

	if (NewHealth <= 0.0f)
	{
		bIsOpened = true;
		OpenGiftBox();
	}
}

void AGiftBoxActor::OpenGiftBox()
{
	// Отключаем коллизию коробки перед спавном монеты
	SetActorEnableCollision(false);

	const FVector SpawnLocation = GetActorLocation();

	// 1. Запускаем эффект конфетти чуть выше центра коробки
	if (ConfettiVFX)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			ConfettiVFX,
			SpawnLocation + FVector(0.f, 0.f, 20.f),
			GetActorRotation()
		);
	}

	// 2. Проигрываем звук хлопушки / открытия подарка
	if (OpenSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, OpenSound, SpawnLocation);
	}

	// 3. Спавним монетки (с небольшим случайным разбросом, если их несколько)
	if (CoinClass)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		for (int32 i = 0; i < CoinsCount; ++i)
		{
			FVector RandomSpread = (CoinsCount > 1)
				? FVector(FMath::RandRange(-25.f, 25.f), FMath::RandRange(-25.f, 25.f), 0.f)
				: FVector::ZeroVector;

			GetWorld()->SpawnActor<AActor>(
				CoinClass,
				SpawnLocation + CoinSpawnOffset + RandomSpread,
				FRotator::ZeroRotator,
				SpawnParams
			);
		}
	}

	// 4. Удаляем подарок со сцены
	Destroy();
}
