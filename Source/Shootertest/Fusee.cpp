// Fill out your copyright notice in the Description page of Project Settings.


#include "Fusee.h"

#include "Meteore.h"
#include "Components/BoxComponent.h"
#include "Particles/ParticleSystem.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AFusee::AFusee()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	// Create BoxComponent and set as RootComponent for the Actor
	BoxCollision = CreateDefaultSubobject<UBoxComponent>("BoxCollision");
	RootComponent = BoxCollision;

	// Create StaticMeshComponent and Attach to BoxComponent
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(BoxCollision);

	NombreVies = 10;
}

void AFusee::BeginPlay()
{
	Super::BeginPlay();

	// Bind function OnActorBeginOverlap with your class function OnOverlap
	this->OnActorBeginOverlap.AddDynamic(this, &AFusee::OnOverlap);

	// Bind function OnActorBeginOverlap with your class function EndOverlap
	this->OnActorEndOverlap.AddDynamic(this, &AFusee::OnEndOverlap);
}


void AFusee::OnOverlap(AActor* MyActor, AActor* OtherActor)
{
	if (auto Meteore = Cast<AMeteore>(OtherActor))
	{
		this->NombreVies -= 1;
		if (this->NombreVies <= 0)
		{
			if (Particle != NULL)
			{
				FTransform ParticleT;

				ParticleT.SetLocation(this->GetActorLocation());
				ParticleT.SetScale3D(FVector(3, 3, 3));
				UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), Particle, ParticleT, true);
				
			}
		}
	}
}

void AFusee::OnEndOverlap(AActor* MyActor, AActor* OtherActor)
{
	//TODO: Si une idée, la mettre ici
}


