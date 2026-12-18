// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon2.h"
#include "ABaseMeleeWeapon.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"

// Sets default values
AWeapon2::AWeapon2()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	WeaponRoot2 = CreateDefaultSubobject<USceneComponent>(TEXT("WeaponRoot2"));
	RootComponent = WeaponRoot2;

	WeaponMesh2 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh2"));
	WeaponMesh2->SetupAttachment(RootComponent);
	WeaponMesh2->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	HitBoxCollision2 = CreateDefaultSubobject<UBoxComponent>(TEXT("HitboxCollision2"));
	HitBoxCollision2->SetupAttachment(WeaponMesh2);
	HitBoxCollision2->SetBoxExtent(FVector(10.0f, 10.0f, 50.0f));
	HitBoxCollision2->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HitBoxCollision2->SetCollisionResponseToAllChannels(ECR_Ignore);
	HitBoxCollision2->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	HitBoxCollision2->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);

	WeaponBuff2 = 1.5f;
	WeaponDamage2 = 10.0f;
	KnockbackForce2 = 1000.0f;
}

// Called when the game starts or when spawned
void AWeapon2::BeginPlay()
{
	Super::BeginPlay();
	HitBoxCollision2->OnComponentBeginOverlap.AddDynamic(this, &AWeapon2::OnHitboxBeginOverlap);
}

// Called every frame
void AWeapon2::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWeapon2::OnHitboxBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == this) return;
	if (OtherActor == GetOwner() || OtherActor == GetInstigator()) return;
	if (GetOwner() && OtherActor->GetOwner() == GetOwner()) return;
	if (HitActorsThisSwing2.Contains(OtherActor)) return;
	HitActorsThisSwing2.Add(OtherActor);
	UGameplayStatics::ApplyDamage(OtherActor, WeaponDamage2, GetInstigatorController(), this, UDamageType::StaticClass());

	ACharacter* TargetCharacter = Cast<ACharacter>(OtherActor);
	if (TargetCharacter) {
		FVector LaunchDirection = OtherActor->GetActorLocation() - GetActorLocation();
		LaunchDirection.Z = 10.0f;
		LaunchDirection.Normalize();
		TargetCharacter->LaunchCharacter(LaunchDirection * KnockbackForce2, true, true);
	}
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red,
		FString::Printf(TEXT("Udar mechom po: %s na %.0f HP"), *OtherActor->GetName(), WeaponDamage2));

}
void AWeapon2::EnableHitbox2()
{
	HitActorsThisSwing2.Empty();
	HitBoxCollision2->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Yellow, TEXT("Hitbox: ON"));
}

void AWeapon2::DisableHitbox2()
{
	HitBoxCollision2->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HitActorsThisSwing2.Empty();

	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Yellow, TEXT("Hitbox: OFF"));
}

void AWeapon2::SetBuff()
{
	if (PrimaryWeaponRef)
	{
		PrimaryWeaponRef->ReceiveDamageBuff(WeaponBuff2, BuffDuration2);
	}
	else if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("Weapon2: PrimaryWeaponRef ne zadana!"));
	}
}

