// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCamera.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/SphereComponent.h"

APlayerCamera::APlayerCamera()
{
	PrimaryActorTick.bCanEverTick = true;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 200.0f;
	CameraBoom->SetUsingAbsoluteRotation(true);
	CameraBoom->bUsePawnControlRotation = false;
	CameraBoom->SetRelativeRotation(FRotator(0.f, 0.f, 0.f));
	CameraBoom->bDoCollisionTest = false;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
}

void APlayerCamera::BeginPlay()
{
	Super::BeginPlay();
	
	auto TargetController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	TargetController->SetViewTarget(this);
	TargetPawn = TargetController->GetPawn();
}

void APlayerCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (TargetPawn == nullptr)
	{
		return;
	}

	auto ActorLocation = GetActorLocation();
	auto PlanetControllerLocation = TargetPawn->GetActorLocation();
	auto TargetLocation = FVector(PlanetControllerLocation.X, ActorLocation.Y, ActorLocation.Z);
	SetActorLocation(TargetLocation);
}

void APlayerCamera::ViewBehind(bool behind)
{
	CameraBoom->SetRelativeRotation(FRotator(0.f, behind ? 180.f : 0.0f, 0.f));
}