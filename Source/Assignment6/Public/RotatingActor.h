// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "RotatingActor.generated.h"

UCLASS()
class ASSIGNMENT6_API ARotatingActor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ARotatingActor();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collsion")
	class UBoxComponent* CollisionBox;

protected:
	// Called when the game starts or when spawned
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MovingActor|Components")
	USceneComponent* SceneRoot;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MovingActor|Components")
	UStaticMeshComponent* StaticMeshComp;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MovingActor|Properties")
	float RotationSpeed;

	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
