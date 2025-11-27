// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "PlayerCamera.generated.h"

UCLASS()
class APRILFOOLSJAM_API APlayerCamera : public AActor
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* CameraBoom;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* FollowCamera;

public:	
	APlayerCamera();
	virtual void Tick(float DeltaTime) override;
	void ViewBehind(bool behind);

protected:
	virtual void BeginPlay() override;

private:	

	APawn* TargetPawn;
};
