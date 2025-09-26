// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Fusee.generated.h"

UCLASS()
class SHOOTERTEST_API AFusee : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFusee();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere)
	class UBoxComponent* BoxCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess="true"))
	class UStaticMeshComponent* StaticMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess="true"))
	int NombreVies;

	UPROPERTY(EditAnywhere, Category="Particles")
	class UParticleSystem* Particle;

private:
	UFUNCTION()
		void OnOverlap(AActor* MyActor, AActor* OtherActor);

	UFUNCTION()
		void OnEndOverlap(AActor* MyActor, AActor* OtherActor);
	

};
