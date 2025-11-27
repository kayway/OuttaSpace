// Fill out your copyright notice in the Description page of Project Settings.


#include "PlanetController.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/InputComponent.h"
#include "InputAction.h"
#include "EnhancedInputComponent.h"
#include "Components/SphereComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "GameFramework/GameModeBase.h"

// Sets default values
APlanetController::APlanetController()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MovementComponent = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("MovementComponent"));
	Tags.Add(FName("Player"));
}

// Called when the game starts or when spawned
void APlanetController::BeginPlay()
{
	Super::BeginPlay();
	
	auto Location = GetActorLocation();
	SpawnLocation = FVector2D(Location.Y, Location.Z);
	
	auto actor = UGameplayStatics::GetActorOfClass(GetWorld(), APlayerCamera::StaticClass());
	PlayerCam = Cast<APlayerCamera>(actor);

	InitialSpeed = ForwardSpeed;
	CreateMappingContext();
	IsDead = false;
}

void APlanetController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (IsDead)
	{
		return;
	}

	//We add a bit of movement input to resolve  physics as pawns cannot have simulate physics enabled :O
	AddMovementInput(FVector::ForwardVector, 0.01f, true);
	
	if (HasTeleported)
	{
		auto Location = GetActorLocation();
		SpawnLocation = FVector2D(Location.Y, Location.Z);
		MovementComponent->Velocity = FVector::ZeroVector;
	}
	auto CurrentLocation = GetActorLocation();
	
	auto Max = SpawnLocation + MaxExtents;
	auto Min = SpawnLocation - MaxExtents;
	auto ClampedY = FMath::Clamp(CurrentLocation.Y, Min.X, Max.X);
	auto ClampedZ = FMath::Clamp(CurrentLocation.Z, Min.Y, Max.Y);

	ForwardSpeed = FMath::Clamp(ForwardSpeed + ForwardAcceleration * DeltaTime,
		InitialSpeed,
		ForwardMaxSpeed);

	SetActorLocation(FVector(CurrentLocation.X + ForwardSpeed, ClampedY, ClampedZ));

	auto Velocity = MovementComponent->Velocity;
	auto NewRotation = Velocity.ToOrientationRotator();

	NewRotation.Yaw = GetActorRotation().Yaw + SpinSpeed * DeltaTime;

	SetActorRotation(NewRotation);
}

void APlanetController::CreateMappingContext()
{
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void APlanetController::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlanetController::Move);
		EnhancedInputComponent->BindAction(LookBehindAction, ETriggerEvent::Triggered, this, &APlanetController::LookBehind);
		EnhancedInputComponent->BindAction(LookBehindAction, ETriggerEvent::Completed, this, &APlanetController::LookForward);
		EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Triggered, this, &APlanetController::TogglePause);

	}

}

void APlanetController::Move(const FInputActionInstance& Instance)
{
	FVector2D MovementVector = Instance.GetValue().Get<FVector2D>() * 5.0f;

	if (Controller != nullptr)
	{
		AddMovementInput(FVector::UpVector, MovementVector.Y);
		AddMovementInput(FVector::RightVector, MovementVector.X);
	}
}

void APlanetController::LookBehind(const FInputActionInstance& Instance)
{
	PlayerCam->ViewBehind(true);
}
void APlanetController::LookForward(const FInputActionInstance& Instance)
{
	PlayerCam->ViewBehind(false);
}

void APlanetController::TogglePause(const FInputActionInstance& Instance)
{
	IsPaused = Instance.GetValue().Get<bool>();
	auto PlayerController = GetWorld()->GetFirstPlayerController();

	if (!IsPaused)
	{
		if (!PauseMenuWidget)
		{
			PauseMenuWidget = CreateWidget<UUserWidget>(PlayerController, PauseMenuWidgetType);
		}

		if (PauseMenuWidget)
		{
			PauseMenuWidget->AddToViewport();
			PlayerController->SetInputMode(FInputModeUIOnly());
			PlayerController->SetShowMouseCursor(true);
			PlayerController->SetPause(true);
		}
		IsPaused = true;
	}
	else
	{
		if (PauseMenuWidget)
		{
			PauseMenuWidget->RemoveFromViewport();
			PlayerController->SetInputMode(FInputModeGameOnly());
			PlayerController->SetShowMouseCursor(false);
			PlayerController->SetPause(false);
		}
	}
}

void APlanetController::KillPlanet()
{
	DetachFromControllerPendingDestroy();
	IsDead = true;
}