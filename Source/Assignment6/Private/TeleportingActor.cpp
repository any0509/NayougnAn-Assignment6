// Fill out your copyright notice in the Description page of Project Settings.


#include "TeleportingActor.h"

// Sets default values
ATeleportingActor::ATeleportingActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = CollisionBox;
	CollisionBox->SetBoxExtent(FVector(150.0f, 150.0f, 25.0f));
	CollisionBox->SetCollisionProfileName(TEXT("BlockAll"));

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(RootComponent);
	StaticMeshComp->SetRelativeLocation(FVector(0.0f));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/Hour_of_Code/Static_Meshes/SM_Platform_M.SM_Platform_M"));
	if (MeshAsset.Succeeded())
	{
		StaticMeshComp->SetStaticMesh(MeshAsset.Object);
	}
}

// Called when the game starts or when spawned
void ATeleportingActor::BeginPlay()
{
	Super::BeginPlay();
	
	GetWorldTimerManager().SetTimer(
		MemberTimeHandle,
		this,
		&ATeleportingActor::Teleport,
		MoveInterval,
		true
	);

	SpawnLocation = GetActorLocation();
}

// Called every frame
void ATeleportingActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATeleportingActor::Teleport()
{
	FVector NewLocation = GetActorLocation();
	NewLocation.X = SpawnLocation.X + FMath::RandRange(-MoveRadius, MoveRadius);
	NewLocation.Y = SpawnLocation.Y;
	NewLocation.Z = SpawnLocation.Z;
	//NewLocation.Y = SpawnLocation.Y + 100.0f;

	/*NewLocation.X = SpawnLocation.X + FMath::FRandRange(-MoveRadius, MoveRadius);
	NewLocation.Y = SpawnLocation.Y + FMath::FRandRange(-MoveRadius, MoveRadius);
	NewLocation.Z = SpawnLocation.Z;*/

	SetActorLocation(NewLocation);
}

