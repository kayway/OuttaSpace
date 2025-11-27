// Fill out your copyright notice in the Description page of Project Settings.


#include "AsteroidSpawner.h"

// Sets default values
AAsteroidSpawner::AAsteroidSpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

    if (Asteroids.Num() > 0) // Ensure there's at least one mesh in the list
    {
        int32 RandomIndex = FMath::RandRange(0, Asteroids.Num() - 1);
        UStaticMesh* RandomMesh = Asteroids[RandomIndex];

        if (RandomMesh)
        {
            MeshComp->SetStaticMesh(RandomMesh);
        }
    }
}

// Called when the game starts or when spawned
void AAsteroidSpawner::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AAsteroidSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

