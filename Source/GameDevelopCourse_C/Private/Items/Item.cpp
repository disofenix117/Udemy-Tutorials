// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Item.h"
#include  "Global/Slash.h"
#include "GameDevelopCourse_C/DebugMacros.h"


// Sets default values
AItem::AItem()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Item"));
}


// Called when the game starts or when spawned
void AItem::BeginPlay()
{
	Super::BeginPlay();

	UWorld* world = GetWorld();
	FVector ActorLocation = GetActorLocation();
	FVector Forward = GetActorForwardVector();

	//print opc 1
	UE_LOG(LogTemp, Warning, TEXT("Begin play llamado"));

	//print opc 2
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(1, 60.f, FColor::Emerald, FString("MEnsaje en consola por codigo"));
	}


	Draw_SphereGrid(GetActorLocation());
	DrawVector(ActorLocation, ActorLocation+ Forward* 60.f);


}

// Called every frame
void AItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UE_LOG(LogTemp, Warning, TEXT("DeltaTime: %f"),DeltaTime);
	
	if (GEngine)
	{
		FString Name = GetName();
		FString Message = FString::Printf(TEXT("ItemName: %s"),*Name);		///*= apuntador al arreglo de caracteres debe llevar siempre
		GEngine->AddOnScreenDebugMessage(1, 60.f, FColor::Emerald, Message);
	}
	

}

