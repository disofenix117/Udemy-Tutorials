// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "SlashAnimInstance.generated.h"


/**
 * 
 */
UCLASS()
class GAMEDEVELOPCOURSE_C_API USlashAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float deltatime) override;

	UPROPERTY(BlueprintReadOnly)
	class ADFXCharacter* SlashCharacter;
	class UCharacterMovementCompoment* slashCharacterMovement;


};
