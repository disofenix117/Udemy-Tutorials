// Fill out your copyright notice in the Description page of Project Settings.


#include "Bird.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"


#include "GroomComponent.h"


// Sets default values
ABird::ABird()
{
 	 
	PrimaryActorTick.bCanEverTick = true;
/*
* INITS
*/
	//Capsula colisionadora
	CapsuleCollider = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule Collider"));	
	CapsuleCollider->SetCapsuleHalfHeight(20.f);
	CapsuleCollider->SetCapsuleRadius(15.f);

	SetRootComponent(CapsuleCollider);
	//Modelado
	BirdMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Bird Mesh"));
	BirdMesh->SetupAttachment(GetRootComponent());

	//Brazo Camara
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->TargetArmLength = 300.f;

	//Camara
	CamView = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera View"));
	CamView->SetupAttachment(SpringArm);

	AutoPossessPlayer = EAutoReceiveInput::Player0;
	

}

// Called when the game starts or when spawned
void ABird::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABird::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ABird::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	/*
	**	Asignacion de funciones en base a los INPUT del proyecto
	*/
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAxis(FName("MoveForward"),this,&ABird::MoveForward);//Asigna el Axis del controlador al poseerlo. (&= Indica la direccion de la funcion que va a utilizar el eje/evento)
	PlayerInputComponent->BindAxis(FName("Turn"),this,&ABird::MoveTurn);//Asigna el Axis del controlador al poseerlo. (&= Indica la direccion de la funcion que va a utilizar el eje/evento)
	PlayerInputComponent->BindAxis(FName("LookUp"),this,&ABird::lookUp);//Asigna el Axis del controlador al poseerlo. (&= Indica la direccion de la funcion que va a utilizar el eje/evento)
}

void ABird::MoveForward(float val)
{
	//	UE_LOG(LogTemp, Warning, TEXT("Val ForwardAxis: %f"),val);
	if (Controller && (val != 0.f))
	{
		FVector Forward= GetActorForwardVector();
		AddMovementInput(Forward, val);

	}

}

void ABird::MoveTurn(float val)
{
	
		AddControllerYawInput(val);
	
}
void ABird::lookUp(float val)
{
		AddControllerPitchInput(val);

	

}

