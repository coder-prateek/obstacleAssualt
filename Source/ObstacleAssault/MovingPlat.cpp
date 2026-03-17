// Fill out your copyright notice in the Description page of Project Settings.

#include "MovingPlat.h"

// Sets default values
AMovingPlat::AMovingPlat()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AMovingPlat::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation();
}

// Called every frame
void AMovingPlat::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	RotatePlatform(DeltaTime);
	FVector CurrentLocation = GetActorLocation();
	CurrentLocation = CurrentLocation + (PlatformVelocity * DeltaTime);
	SetActorLocation(CurrentLocation);
	DistanceMoved = FVector::Dist(StartLocation, CurrentLocation);

	if (DistanceMoved >= MovedDistance)
	{

		float OverShoot = MovedDistance - DistanceMoved;
		FString PlatformName = GetName();
		UE_LOG(LogTemp, Display, TEXT("%s overshoot by %f"), *PlatformName, OverShoot);

		FVector Direction = PlatformVelocity.GetSafeNormal();
		FVector NewStartLocation = StartLocation + Direction * MovedDistance;
		SetActorLocation(NewStartLocation);

		StartLocation = NewStartLocation;
		PlatformVelocity = -PlatformVelocity;
	}
}

void AMovingPlat ::RotatePlatform(float DeltaTime)
{
	AddActorLocalRotation(RotationVelocity * DeltaTime);
}