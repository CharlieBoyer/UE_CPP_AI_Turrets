// Fill out your copyright notice in the Description page of Project Settings.


#include "Turret.h"


ATurret::ATurret()
{
	PrimaryActorTick.bCanEverTick = true;

	Arrow = CreateDefaultSubobject<UArrowComponent>("Arrow");
	ProjectileShooterComponent = CreateDefaultSubobject<UProjectileShooterComponent>("FireSystem");
	TargetingComponent = CreateDefaultSubobject<UTargetingComponent>("TargetingSystem");
	TurretBase = CreateDefaultSubobject<UStaticMeshComponent>("Base");
	TurretHead = CreateDefaultSubobject<UStaticMeshComponent>("Head");
	CanonTransformComponent = CreateDefaultSubobject<USceneComponent>("Canon");
	
	TurretBase->SetupAttachment(TargetingComponent->SphereCollisionComponent);
	TurretHead->SetupAttachment(TargetingComponent->SphereCollisionComponent);
	TurretBase->SetupAttachment(TurretHead);
}

void ATurret::BeginPlay()
{
	Super::BeginPlay();
}

void ATurret::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	

	if (_timer > 1 / AttackRate)
	{
		_timer -= 1 / AttackRate;
		
		if (TargetingComponent->ActorsInRange.Num() > 0 && IsValid(TargetingComponent->ActorsInRange[0]))
		{
			ProjectileShooterComponent->ShootAtLocation(CanonTransformComponent, TargetingComponent->ActorsInRange[0]);
		}
	}

	_timer += DeltaTime;
}
