// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"

// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
    Super::BeginPlay();

    UE_LOG(LogTemp, Warning, TEXT("Hello World!"));

    // 시작 위치
    FVector SpawnLocation = FVector(0.0f, 0.0f, 0.0f);
    SetActorLocation(SpawnLocation);
    UE_LOG(LogTemp, Warning, TEXT("Moved to: %s"), *GetActorLocation().ToString());
    move();
}

int32_t AMyActor::Step() {
    int MinValue = 0;
    int MaxValue = 1;
    int Random_val = FMath::RandRange(MinValue, MaxValue);

    return Random_val;
}
void AMyActor::move()
{
    CurrentPosition = FVector2D::ZeroVector;

    UE_LOG(LogTemp, Warning, TEXT("Starting position: (%f, %f)"), CurrentPosition.X, CurrentPosition.Y);

    for (int i = 0; i < 10; ++i)
    {
        int32 StepX = Step();
        int32 StepY = Step();

        CurrentPosition.X += StepX;
        CurrentPosition.Y += StepY;

        UE_LOG(LogTemp, Warning, TEXT("Step %d: New position is (%f, %f)"), i + 1, CurrentPosition.X, CurrentPosition.Y);
    }
}


// Called every frame
void AMyActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}
