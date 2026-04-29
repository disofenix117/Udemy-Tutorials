 // Fill out your copyright notice in the Description page of Project Settings.


#include "DFXCharacter.h"

#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GroomComponent.h"		


// Sets default values
ADFXCharacter::ADFXCharacter()
{


 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	/*
	PrimaryActorTick.bCanEverTick = true;
	USceneComponent* RootComponent = GetRootComponent();
	TArray<USceneComponent*> ChildComponents;
	RootComponent->GetChildrenComponents(true, ChildComponents);
	*/



	/*	Seteo de los componentes */
	//Rotacion de la camara con respecto al movimiento
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;
	//Rotacion del mesh con respecto al movimiento
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 400.f, 0.f); //Velocidad de interpolacion (LOS EJES ESTAN BUG PERO EL RATE ES EN Z)
	
	//Brazo Camara
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 300.f;
	CameraBoom->bUsePawnControlRotation  = true;
	
	//Camara
	CamView = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera View"));
	CamView->SetupAttachment(CameraBoom);
	
	
	/*
	//Hair
	Hair = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Hair"));
	Hair->SetupAttachment(GetMesh());
	//Hair->AttachmentName = FString("head");
	//Eyebrows
	EyeBrows = CreateDefaultSubobject<UGroomComponent>(TEXT("Eyebrows"));
	EyeBrows->SetupAttachment(GetMesh());
	EyeBrows->AttachmentName = FString("head");
	
	*/
	

}

// Called when the game starts or when spawned
void ADFXCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}
// Called to bind functionality to input
void ADFXCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{

	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis(FName("MoveForward"), this, &ADFXCharacter::MoveForward);//Asigna el Axis del controlador al poseerlo. (&= Indica la direccion de la funcion que va a utilizar el eje/evento)
	PlayerInputComponent->BindAxis(FName("MoveRight"), this, &ADFXCharacter::MoveRight);//Asigna el Axis del controlador al poseerlo. (&= Indica la direccion de la funcion que va a utilizar el eje/evento)
	PlayerInputComponent->BindAxis(FName("Turn"), this, &ADFXCharacter::MoveTurn);//Asigna el Axis del controlador al poseerlo. (&= Indica la direccion de la funcion que va a utilizar el eje/evento)
	PlayerInputComponent->BindAxis(FName("LookUp"), this, &ADFXCharacter::lookUp);//Asigna el Axis del controlador al poseerlo. (&= Indica la direccion de la funcion que va a utilizar el eje/evento)

}



void ADFXCharacter::MoveForward(float val)
{
	//	UE_LOG(LogTemp, Warning, TEXT("Val ForwardAxis: %f"),val);
	if (Controller && (val != 0.f))
	{
		/*
		FVector Forward = GetActorForwardVector();
		AddMovementInput(Forward, val);
		*/

		//Encontrando el frente
		const FRotator ControlRotation= GetControlRotation();
		const FRotator YawRotation(0.f,ControlRotation.Yaw,0.f);

		//Vector Normal
		const FVector Forward=FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X); //X el eje de frente

		AddMovementInput(Forward,val);
		 
	}

}

void ADFXCharacter::MoveRight(float val)
{

	if (Controller && (val != 0.f))
	{
		
		const FRotator ControlRotation = GetControlRotation();
		const FRotator YawRotation(0.f, ControlRotation.Yaw, 0.f);
		//Vctor normal
		const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y); //Y es el eje lateral

		AddMovementInput(Right,val);
	}

}

void ADFXCharacter::MoveTurn(float val)
{
	AddControllerYawInput(val);
	//Hallando el lateral
	const FRotator ControlRotation= GetControlRotation();
	const FRotator YawRotation(0.f,ControlRotation.Yaw,0.f);
	const FVector Direction=FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y); //Y es el eje lateral
	AddMovementInput(Direction,val);

}

void ADFXCharacter::lookUp(float val)
{
	AddControllerPitchInput(val);

}



// Called every frame
void ADFXCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

