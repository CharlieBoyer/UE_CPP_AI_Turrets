// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AutomaticTurret/ProjectileBase.h"
#include "Components/ActorComponent.h"
#include "ProjectileShooterComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UE_TP_ACTORS_AND_AI_API UProjectileShooterComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Blueprint")
	TSubclassOf<AActor> ProjectileRef;

private:
	UPROPERTY()
	TObjectPtr<AActor> _parentActor;

public:
	UProjectileShooterComponent();

	UFUNCTION()
	void ShootAtLocation(const USceneComponent* spawnLocation, const AActor* target) const;

protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
};
