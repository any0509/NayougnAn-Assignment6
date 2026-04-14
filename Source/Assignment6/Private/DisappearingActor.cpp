// Fill out your copyright notice in the Description page of Project Settings.


#include "DisappearingActor.h"

// Sets default values
ADisappearingActor::ADisappearingActor()
{
	/*SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);*/

	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// 박스 콜리전 생성
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));

	// 루트 컴포넌트로 설정
	RootComponent = CollisionBox;
	
	// 박스 크기 설정
	CollisionBox->SetBoxExtent(FVector(150.0f, 150.0f, 25.0f));

	// 콜리전 프로파일 설정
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
void ADisappearingActor::BeginPlay()
{
	Super::BeginPlay();
	GetWorldTimerManager().SetTimer(
		MemberTimeHandle,
		this,
		&ADisappearingActor::Disappear,
		Interval,
		true
	);

}

// Called every frame
void ADisappearingActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ADisappearingActor::Disappear()
{
	bIsVisible = !bIsVisible;

	SetActorHiddenInGame(!bIsVisible);
	SetActorEnableCollision(bIsVisible); 

}

