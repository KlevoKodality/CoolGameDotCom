#include "HealthComponent.h" 

UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	
}

void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	AreYouDead = false;
	CurrentHealth = MaxHealth;
	GetOwner()->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::AnyDamage);
}

void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UHealthComponent::AnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser) {
	CurrentHealth = CurrentHealth - DamageTaken;
	OnDamage.Broadcast(CurrentHealth, DamageTaken, AreYouDead);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);

	if (CurrentHealth == 0.0f and AreYouDead==false) {
		AreYouDead = true;
		OnDeath.Broadcast();
	}
	

}
