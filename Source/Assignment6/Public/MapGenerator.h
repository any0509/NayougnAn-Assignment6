// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MapGenerator.generated.h"

UCLASS()
class ASSIGNMENT6_API AMapGenerator : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AMapGenerator();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MapGenerator|Components")
	USceneComponent* SceneRoot;

	// 스폰할 액터 종류들
	UPROPERTY(EditAnywhere, Category = "Spawn")
	TArray<TSubclassOf<AActor>> SpawnClasses;

	// 스폰 범위
	UPROPERTY(EditAnywhere, Category = "Spawn")
	FVector SpawnRange;

	// 스폰 개수
	UPROPERTY(EditAnywhere, Category = "Spawn")
	int32 SpawnCount;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	void SpawnPlatforms();
	FVector GetRandomSpawnLocation();

};

