// Fill out your copyright notice in the Description page of Project Settings.


#include "MapGenerator.h"
#include "DisappearingActor.h"
#include "MovingActor.h"
#include "RotatingActor.h"
#include "TeleportingActor.h"


// Sets default values
AMapGenerator::AMapGenerator()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);


	SpawnRange = FVector(1000.0f, 1000.0f, 0.0f);
	SpawnCount = 6;
}

// Called when the game starts or when spawned
void AMapGenerator::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Warning, TEXT("MapGenerator Started!"));
	SpawnPlatforms();

}

void AMapGenerator::SpawnPlatforms()
{

	if (SpawnClasses.IsEmpty()) return;

	float Distance = 400.0f;
	FVector Origin = GetActorLocation();

	for (int32 i = 0; i < SpawnCount; ++i)
	{
		
		FVector SpawnLocation = Origin + FVector(0.0f, i * Distance, 0.0f);

		int32 RandIndex = FMath::RandRange(0, SpawnClasses.Num() - 1);
		TSubclassOf<AActor> ChosenClass = SpawnClasses[RandIndex];

		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::DontSpawnIfColliding;

		GetWorld()->SpawnActor<AActor>(
			ChosenClass,
			SpawnLocation,
			FRotator::ZeroRotator,
			Params
		);
		
	}
}

FVector AMapGenerator::GetRandomSpawnLocation()
{
	FVector Origin = GetActorLocation();
	return FVector(
		Origin.X + FMath::FRandRange(-SpawnRange.X, SpawnRange.X),
		Origin.Y + FMath::FRandRange(-SpawnRange.Y, SpawnRange.Y),
		Origin.Z + 50.0f
	);
}

