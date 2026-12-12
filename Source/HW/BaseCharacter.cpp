// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/Engine.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

ABaseCharacter::ABaseCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

	TorchMesh = CreateDefaultSubobject<UStaticMeshComponent>(
		TEXT("TorchMesh")
	);

	TorchMesh->SetupAttachment(GetMesh(), TEXT("TorchSocket"));
	TorchMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	TorchFlameMesh = CreateDefaultSubobject<UStaticMeshComponent>(
		TEXT("TorchFlameMesh")
	);

	TorchFlameMesh->SetupAttachment(TorchMesh);
	TorchFlameMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	TorchFlameMesh->SetVisibility(false);

	TorchLight = CreateDefaultSubobject<UPointLightComponent>(
		TEXT("TorchLight")
	);

	TorchLight->SetupAttachment(TorchMesh);
	TorchLight->SetMobility(EComponentMobility::Movable);
	TorchLight->SetIntensity(TorchLightIntensity);
	TorchLight->SetAttenuationRadius(TorchLightRadius);

	TorchLight->SetLightColor(FLinearColor(1.0f, 0.55f, 0.15f));

	TorchLight->SetVisibility(false);
}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();

	CurrentStamina = MaxStamina;

	bTorchOn = false;

	TorchLight->SetIntensity(TorchLightIntensity);
	TorchLight->SetAttenuationRadius(TorchLightRadius);
	TorchLight->SetVisibility(false);

	TorchFlameMesh->SetVisibility(false);

	if (TorchFlameMesh->GetNumMaterials() > 0)
	{
		TorchFlameMID = TorchFlameMesh->CreateDynamicMaterialInstance(0);

		if (TorchFlameMID)
		{
			TorchFlameMID->SetScalarParameterValue(
				TEXT("EmissiveStrength"),
				0.0f
			);
		}
	}
}

// Called every frame
void ABaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (bIsSprinting)
	{
		CurrentStamina = FMath::Clamp(CurrentStamina - StaminaDrainRate * DeltaTime, 0.0f, MaxStamina);

		if (CurrentStamina <= 0.0f)
		{
			StopSprinting();
		}
	}
	else
	{
		CurrentStamina = FMath::Clamp(CurrentStamina + StaminaRegenRate * DeltaTime, 0.0f, MaxStamina);
	}

	if (GEngine)
	{
		FColor DisplayColor = (CurrentStamina > 20.0f) ? FColor::Green : FColor::Red;
		FString StaminaMsg = FString::Printf(TEXT("Stamina: %.1f / %.1f  |  Sprinting: %s"),
			CurrentStamina, MaxStamina, bIsSprinting ? TEXT("YES") : TEXT("NO"));

		GEngine->AddOnScreenDebugMessage(1, 0.0f, DisplayColor, StaminaMsg);
	}

}

// Called to bind functionality to input
void ABaseCharacter::SetupPlayerInputComponent(
	UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent =
		Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (SprintAction)
		{
			EnhancedInputComponent->BindAction(SprintAction,ETriggerEvent::Started,this,&ABaseCharacter::OnSprintStarted);

			EnhancedInputComponent->BindAction(SprintAction,ETriggerEvent::Completed,this,&ABaseCharacter::OnSprintCompleted);
		}

		if (InteractAction)
		{
			EnhancedInputComponent->BindAction(InteractAction,ETriggerEvent::Started,this,&ABaseCharacter::OnInteract);
		}

		if (TorchAction)
		{
			EnhancedInputComponent->BindAction(TorchAction,ETriggerEvent::Started,this,&ABaseCharacter::ToggleTorch);
		}
	}
}

void ABaseCharacter::OnSprintStarted()
{
	bWantsToSprint = true;

	if (CurrentStamina > 5.0f)
	{
		bIsSprinting = true;
		GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
	}
}

void ABaseCharacter::OnSprintCompleted()
{
	bWantsToSprint = false;
	StopSprinting();
}

void ABaseCharacter::StopSprinting()
{
	bIsSprinting = false;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void ABaseCharacter::OnInteract()
{
	if (OnInteraction.IsBound())
	{
		OnInteraction.Broadcast();
	}
}

void ABaseCharacter::ToggleTorch()
{
	bTorchOn = !bTorchOn;

	TorchLight->SetVisibility(bTorchOn);

	TorchFlameMesh->SetVisibility(bTorchOn);

	if (TorchFlameMID)
	{
		TorchFlameMID->SetScalarParameterValue(TEXT("EmissiveStrength"),bTorchOn ? 20.0f : 0.0f);
	}

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(2,2.0f,bTorchOn ? FColor::Green : FColor::Red,bTorchOn ? TEXT("Torch ON") : TEXT("Torch OFF"));
	}
}