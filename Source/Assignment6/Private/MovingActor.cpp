// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingActor.h"

// Sets default values
AMovingActor::AMovingActor()
{
	
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SetActorLocation(StartLocation);
	MoveSpeed = -800.0f;
	MaxRange = 1000.0f;
	MoveRange = 0.0f;

	// 박스 콜리전 생성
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
void AMovingActor::BeginPlay()
{
	Super::BeginPlay();

}

// Called every frame
void AMovingActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);


	if (abs(MoveRange) >= MaxRange)
	{
		// 이동 방향 바꾸기
		MoveSpeed *= -1;

		// 방향 바꾸기
		//AddActorLocalRotation(FRotator(0.0f, 180.0f, 0.0f));
	}
	DeltaTransform.SetLocation(FVector(MoveSpeed * DeltaTime, 0.0f, 0.0f));
	MoveRange = MoveRange + (MoveSpeed * DeltaTime); // 이동 거리 합하기

	AddActorLocalTransform(DeltaTransform);

}

