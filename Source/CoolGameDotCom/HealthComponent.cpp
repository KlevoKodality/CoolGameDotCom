#include "HealthComponent.h" 

UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	AreYouDead = false;
	MaxHealth = 100.0f;
	CurrentHealth = MaxHealth;
	
}

void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	AActor* Owner = GetOwner();
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("C++ Функция сработала!"));
	}
	if (Owner)
	{
		Owner->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::AnyDamage);
	}
	AreYouDead = false;
	CurrentHealth = MaxHealth;
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UHealthComponent::AnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser) {
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("C++ Функция сработала!"));
	}
	CurrentHealth = CurrentHealth - Damage;
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);

	if (CurrentHealth == 0.0f and AreYouDead==false) {
		AreYouDead = true;
		OnDeath.Broadcast();
	}
	

}
