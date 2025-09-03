// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"
// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
    Count = 10;
    TotalEvent = 0;
    CurrentPosition = FVector2D::ZeroVector;
    PrePosition = FVector2D::ZeroVector;
}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
    Super::BeginPlay();
    CurrentPosition = { 0, 0 };
    UE_LOG(LogTemp, Warning, TEXT("Starting position: (%f, %f)"), CurrentPosition.X, CurrentPosition.Y);
    move(10, 50);
}

float AMyActor::distance(FVector2D first, FVector2D second)
{
    float dx = first.X - second.X;
    float dy = first.Y - second.Y;
    return FMath::Sqrt(FMath::Square(dx) + FMath::Square(dy));
}

void AMyActor::move(int m_Count, int Probability)
{   
    float Total_dis = 0;
    for (int i = 0; i < m_Count; ++i)
    {
        PrePosition = CurrentPosition;

        double Val_X = Step(0, 1);
        double Val_Y = Step(0, 1);

        CurrentPosition.X += Val_X;
        CurrentPosition.Y += Val_Y;

        TriggerEventWithProbability(Probability);
        Total_dis += distance(PrePosition, CurrentPosition);
        UE_LOG(LogTemp, Warning, TEXT("Step %d : New position is (%f, %f)"), i + 1, CurrentPosition.X, CurrentPosition.Y);
    }
    UE_LOG(LogTemp, Warning, TEXT("Total Event %d / Total Distance is %f"), TotalEvent, Total_dis);
}

int32_t AMyActor::Step(int MinValue, int MaxValue) {
    int Random_val = FMath::RandRange(MinValue, MaxValue);
    return Random_val;
}

void AMyActor::TriggerEventWithProbability(int Probability)
{
    int32 RandomValue = FMath::RandRange(1, 100);
    if (RandomValue <= Probability)
    {
        UE_LOG(LogTemp, Log, TEXT("Event Triggered!"));
        ++TotalEvent;
    }
    else
    {
        UE_LOG(LogTemp, Log, TEXT("Event Not Triggered"));
    }
}

// Called every frame
void AMyActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}
