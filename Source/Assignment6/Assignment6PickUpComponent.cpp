// Copyright Epic Games, Inc. All Rights Reserved.

#include "Assignment6PickUpComponent.h"

UAssignment6PickUpComponent::UAssignment6PickUpComponent()
{
	// Setup the Sphere Collision
	SphereRadius = 32.f;
}

void UAssignment6PickUpComponent::BeginPlay()
{
	Super::BeginPlay();

	// Register our Overlap Event
	OnComponentBeginOverlap.AddDynamic(this, &UAssignment6PickUpComponent::OnSphereBeginOverlap);
}

void UAssignment6PickUpComponent::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// Checking if it is a First Person Character overlapping
	AAssignment6Character* Character = Cast<AAssignment6Character>(OtherActor);
	if(Character != nullptr)
	{
		// Notify that the actor is being picked up
		OnPickUp.Broadcast(Character);

		// Unregister from the Overlap Event so it is no longer triggered
		OnComponentBeginOverlap.RemoveAll(this);
	}
}
