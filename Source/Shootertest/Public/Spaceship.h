// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Spaceship.generated.h"

UCLASS()
class SHOOTERTEST_API ASpaceship : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ASpaceship();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void MoveLeftRight(float X);

	void MoveUpDown(float Y);

	void ShootLasers();
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void UpdateScore();

	void LoseLife();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Score")
	int score;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Vies")
	int vies;
	
private:
	UPROPERTY(VisibleAnywhere)
	class UBoxComponent* BoxCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess="true"))
	class UStaticMeshComponent* StaticMesh;

	UPROPERTY(Category = Pawn, VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess="true"))
	UPawnMovementComponent* MovementComponent;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> ObjectToShoot;


};
