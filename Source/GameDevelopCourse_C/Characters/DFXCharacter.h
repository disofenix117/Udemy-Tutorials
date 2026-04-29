 // Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DFXCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UGroomComponent;

UCLASS()
class GAMEDEVELOPCOURSE_C_API ADFXCharacter : public ACharacter
{
	GENERATED_BODY()


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void MoveForward(float val);
	void MoveRight(float val);
	void MoveTurn(float val);
	void lookUp(float val);

public:	
	ADFXCharacter();
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	UPROPERTY(VisibleAnywhere)
	USpringArmComponent* CameraBoom;
	UPROPERTY(VisibleAnywhere)
	UCameraComponent* CamView;
	
	/*	 Variablescabello no funciono :(
	UPROPERTY(EditAnywhere, Category="Hair")
	USkeletalMeshComponent* Hair;
	UPROPERTY(VisibleAnywhere, Category="Hair")
	UGroomComponent* EyeBrows;
	*/
};
