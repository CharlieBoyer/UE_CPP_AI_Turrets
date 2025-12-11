// Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectileShooterComponent.h"

#include "Kismet/KismetMaterialLibrary.h"
#include "Kismet/KismetMathLibrary.h"


UProjectileShooterComponent::UProjectileShooterComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	_parentActor = Cast<AActor>(GetOuter());
}

void UProjectileShooterComponent::ShootAtLocation(const USceneComponent* spawnLocation, const AActor* target) const
{
	FVector location = spawnLocation->GetComponentLocation();
	GEngine->AddOnScreenDebugMessage(INDEX_NONE, 3, FColor::Orange, "Ammo spawn location" + location.ToString());

	AProjectileBase* ammunition = Cast<AProjectileBase>(GetWorld()->SpawnActor(ProjectileRef, &location));

	// ammunition->SetActorRotation(UKismetMathLibrary::FindLookAtRotation(_parentActor->GetActorLocation(), target->GetActorLocation()));
}


void UProjectileShooterComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UProjectileShooterComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                                FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}
