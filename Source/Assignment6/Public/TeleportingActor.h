// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "TeleportingActor.generated.h"

UCLASS()
class ASSIGNMENT6_API ATeleportingActor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ATeleportingActor();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collsion")
	class UBoxComponent* CollisionBox;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TeleportingActor|Components");
	USceneComponent* SceneRoot;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TeleportingActor|Components");
	UStaticMeshComponent* StaticMeshComp;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float MoveInterval = 2.0f;
	UPROPERTY(EditAnywhere, Category = "Movement")
	float MoveRadius = 500.0f;

	FTimerHandle MemberTimeHandle;
	void Teleport();
	FVector SpawnLocation;


public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
