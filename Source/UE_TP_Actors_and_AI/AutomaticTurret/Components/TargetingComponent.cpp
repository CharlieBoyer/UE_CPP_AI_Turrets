// Fill out your copyright notice in the Description page of Project Settings.


#include "TargetingComponent.h"
#include "GameFramework/Character.h"
#include "Interfaces/IPluginManager.h"
#include "Template/UE_TP_Actors_and_AICharacter.h"

UTargetingComponent::UTargetingComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	SphereCollisionComponent = CreateDefaultSubobject<USphereComponent>("Sphere Collider");
}


void UTargetingComponent::BeginPlay()
{
	Super::BeginPlay();

	WorldContext = GetWorld();
	ParentActor = Cast<AActor>(GetOuter());
	SphereCollisionComponent->SetSphereRadius(TargetRange);
	SphereCollisionComponent->OnComponentBeginOverlap.AddUniqueDynamic(this, &UTargetingComponent::RegisterTarget);
	SphereCollisionComponent->OnComponentEndOverlap.AddUniqueDynamic(this, &UTargetingComponent::UnregisterTarget);
}

void UTargetingComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                        FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UTargetingComponent::RegisterTarget(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                         UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                         const FHitResult& SweepResult)
{
	bool checkClass = OtherActor->IsA<AUE_TP_Actors_and_AICharacter>();
	if (checkClass == false)
		return;

	ActorsInRange.AddUnique(OtherActor);
	ActorsInRange.Sort([this](const AActor& RHS, const AActor& LHS)
	{
		return LHS.GetDistanceTo(ParentActor) > RHS.GetDistanceTo(ParentActor);
	});

	FString debug = "New target: " + OtherActor->GetName() + " at " + FString::SanitizeFloat(
		ParentActor->GetDistanceTo(OtherActor));

	// GEngine->AddOnScreenDebugMessage(INDEX_NONE, 3.0f, FColor::Cyan, debug);
}

void UTargetingComponent::UnregisterTarget(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                           UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ActorsInRange.Remove(OtherActor);
}
