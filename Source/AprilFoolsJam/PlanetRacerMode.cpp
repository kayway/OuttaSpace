// Fill out your copyright notice in the Description page of Project Settings.


#include "PlanetRacerMode.h"
#include "UObject/ConstructorHelpers.h"

APlanetRacerMode::APlanetRacerMode()
{
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/Blueprints/Actors/BP_PlayerPlanet"));

	if (PlayerPawnBPClass.Succeeded())
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}

	//GameStateClass = APlanetRacerMode::StaticClass();
}
