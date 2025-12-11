// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/ProjectileShooterComponent.h"
#include "Components/TargetingComponent.h"
#include "Turret.generated.h"

UCLASS()
class UE_TP_ACTORS_AND_AI_API ATurret : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UArrowComponent> Arrow;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UProjectileShooterComponent> ProjectileShooterComponent;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UTargetingComponent> TargetingComponent;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> TurretBase;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> TurretHead;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneComponent> CanonTransformComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Behavior")
	float AttackRate = 1.0f;

private:
	float _timer = 0.0f;
	
public:
	ATurret();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
};
