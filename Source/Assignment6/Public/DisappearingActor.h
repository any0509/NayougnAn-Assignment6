// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "DisappearingActor.generated.h"

UCLASS()
class ASSIGNMENT6_API ADisappearingActor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADisappearingActor();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collsion")
	class UBoxComponent* CollisionBox;

protected:
	// Called when the game starts or when spawned

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DisappearingActor|Components")
	USceneComponent* SceneRoot;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DisappearingActor|Components")
	UStaticMeshComponent* StaticMeshComp;

	FTimerHandle MemberTimeHandle;
	void Disappear();

	UPROPERTY(EditAnywhere, Category = "Timer")
	float Interval = 2.0f;
	bool bIsVisible = true;

	virtual void BeginPlay() override;


public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
