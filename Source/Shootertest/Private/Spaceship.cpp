// Fill out your copyright notice in the Description page of Project Settings.


#include "Spaceship.h"
#include "Components/BoxComponent.h"
#include "GameFramework/FloatingPawnMovement.h"

// Sets default values
ASpaceship::ASpaceship()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	BoxCollision = CreateDefaultSubobject<UBoxComponent>("BoxCollision");
	RootComponent = BoxCollision;

	// Create StaticMeshComponent and Attach to BoxComponent
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(BoxCollision);

	MovementComponent = CreateDefaultSubobject<UPawnMovementComponent, UFloatingPawnMovement>(TEXT("MovementComponent"));
	MovementComponent->UpdatedComponent = BoxCollision;

	score = 0;
	vies = 3;
}

// Called when the game starts or when spawned
void ASpaceship::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ASpaceship::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ASpaceship::MoveLeftRight(float X)
{
if (MovementComponent)
	{
		AddMovementInput(FVector(1, 0.0f, 0.0f), X * 10);
	}
}
void ASpaceship::MoveUpDown(float Y)
{
	if (MovementComponent)
	{
		AddMovementInput(FVector(0.0f, 1, 0.0f), Y * 10);
	}
}

void ASpaceship::ShootLasers()
{
	FVector LaserLocation = GetActorLocation() + FVector(150, 0, 0);
	if (ObjectToShoot)
	{
		GetWorld()->SpawnActor<AActor>(ObjectToShoot, LaserLocation, FRotator(0, 0, 0));
	}
}

void ASpaceship::UpdateScore()
{
	score++;
}

void ASpaceship::LoseLife()
{
	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("Vies %d"), vies));	
	vies--;
	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("Vies après : %d"), vies));	
}


// Called to bind functionality to input
void ASpaceship::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	check(PlayerInputComponent);

	PlayerInputComponent->BindAxis("MoveLeftRight", this, &ASpaceship::MoveLeftRight);
	PlayerInputComponent->BindAxis("MoveUpDown", this, &ASpaceship::MoveUpDown);
	PlayerInputComponent->BindAction("ShootLasers", IE_Pressed, this, &ASpaceship::ShootLasers);
}

