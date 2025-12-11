// Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectileBase.h"

#include "Components/ArrowComponent.h"


AProjectileBase::AProjectileBase()
{
	PrimaryActorTick.bCanEverTick = true;

	Arrow = CreateDefaultSubobject<UArrowComponent>("Forward");
	MeshRenderer = CreateDefaultSubobject<UStaticMeshComponent>("Ammo");
	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>("Projectile");
	SphereCollisionComponent = CreateDefaultSubobject<USphereComponent>("Collision");

	RootComponent = SphereCollisionComponent;

	Arrow->SetupAttachment(SphereCollisionComponent);
	MeshRenderer->SetupAttachment(SphereCollisionComponent);

	MeshRenderer->SetStaticMesh(Mesh);

	ProjectileMovementComponent->InitialSpeed = BaseInertia;
	ProjectileMovementComponent->MaxSpeed = BaseInertia;
	ProjectileMovementComponent->ProjectileGravityScale = 0;
}

void AProjectileBase::BeginPlay()
{
	Super::BeginPlay();

	ProjectileMovementComponent->InitialSpeed = BaseInertia;
	ProjectileMovementComponent->MaxSpeed = BaseInertia;
	ProjectileMovementComponent->Velocity = RootComponent->GetForwardVector();
	ProjectileMovementComponent->ProjectileGravityScale = 0;
}

void AProjectileBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
