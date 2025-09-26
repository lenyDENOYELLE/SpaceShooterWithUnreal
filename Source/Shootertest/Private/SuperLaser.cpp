// Fill out your copyright notice in the Description page of Project Settings.


#include "SuperLaser.h"

#include "MurDeCollision.h"
#include "Components/BoxComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Shootertest/Meteore.h"

// Sets default values
ASuperLaser::ASuperLaser()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BoxCollision = CreateDefaultSubobject<UBoxComponent>("BoxCollision");
	RootComponent = BoxCollision;

	// Create StaticMeshComponent and Attach to BoxComponent
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(BoxCollision);

	MovementComponent = CreateDefaultSubobject<UPawnMovementComponent, UFloatingPawnMovement>(TEXT("MovementComponent"));
	MovementComponent->UpdatedComponent = BoxCollision;

}

// Called when the game starts or when spawned
void ASuperLaser::BeginPlay()
{
	Super::BeginPlay();
	// Bind function OnActorBeginOverlap with your class function OnOverlap
	this->OnActorBeginOverlap.AddDynamic(this, &ASuperLaser::OnOverlap);

	// Bind function OnActorBeginOverlap with your class function EndOverlap
	this->OnActorEndOverlap.AddDynamic(this, &ASuperLaser::OnEndOverlap);
}

// Called every frame
void ASuperLaser::Tick(float DeltaTime)
{
	
	if (MovementComponent)
	{
		AddMovementInput(FVector(1, 0, 0.0f), 10);
	}
	Super::Tick(DeltaTime);

}

void ASuperLaser::OnOverlap(AActor* MyActor, AActor* OtherActor)
{
	if (auto Meteore = Cast<AMeteore>(OtherActor))
	{
		OtherActor->Destroy();
		Destroy();
	}
	else if (auto Murdecollision = Cast<AMurDeCollision>(OtherActor))
	{
		Destroy();
	}
}

void ASuperLaser::OnEndOverlap(AActor* MyActor, AActor* OtherActor)
{
	printf("Escape");
}

