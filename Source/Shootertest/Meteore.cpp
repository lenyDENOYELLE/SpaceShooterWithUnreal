// Fill out your copyright notice in the Description page of Project Settings.


#include "Meteore.h"

#include "MurDeCollision.h"
#include "Spaceship.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Components/BoxComponent.h"

// Sets default values
AMeteore::AMeteore()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	// Create BoxComponent and set as RootComponent for the Actor
	BoxCollision = CreateDefaultSubobject<UBoxComponent>("BoxCollision");
	RootComponent = BoxCollision;

	// Create StaticMeshComponent and Attach to BoxComponent
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(BoxCollision);

	MovementComponent = CreateDefaultSubobject<UPawnMovementComponent, UFloatingPawnMovement>(TEXT("MovementComponent"));
	MovementComponent->UpdatedComponent = BoxCollision;

}

// Called when the game starts or when spawned
void AMeteore::BeginPlay()
{
	Super::BeginPlay();
	// Bind function OnActorBeginOverlap with your class function OnOverlap
	this->OnActorBeginOverlap.AddDynamic(this, &AMeteore::OnOverlap);

	// Bind function OnActorBeginOverlap with your class function EndOverlap
	this->OnActorEndOverlap.AddDynamic(this, &AMeteore::OnEndOverlap);
	
}

// Called every frame
void AMeteore::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	AddMovementInput(FVector(-0.5, 0, 0.0f), 2);
}

void AMeteore::OnOverlap(AActor* MyActor, AActor* OtherActor)
{
	if (auto Spaceship = Cast<ASpaceship>(OtherActor))
 	{
		Spaceship->LoseLife();
 		Destroy();
 	}
	if (auto Murdecollision = Cast<AMurDeCollision>(OtherActor))
	{
		Destroy();
	}
	
}

void AMeteore::OnEndOverlap(AActor* MyActor, AActor* OtherActor)
{
	//
}

