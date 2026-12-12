#pragma once

#include "HWCharacter.h"
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "BaseCharacter.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInteractionSignature);

class UInputAction;
class UInputMappingContext;
class UStaticMeshComponent;
class UPointLightComponent;
class UMaterialInstanceDynamic;

UCLASS()
class HW_API ABaseCharacter : public AHWCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABaseCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> TorchAction;

void ToggleTorch();
	void OnSprintStarted();
	void OnSprintCompleted();
	void OnInteract();

public:	
	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnInteractionSignature OnInteraction;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Torch")
	TObjectPtr<UStaticMeshComponent> TorchMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Torch")
	TObjectPtr<UStaticMeshComponent> TorchFlameMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Torch")
	TObjectPtr<UPointLightComponent> TorchLight;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Torch")
	float TorchLightRadius = 900.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Torch")
	float TorchLightIntensity = 1000.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Torch")
	bool bTorchOn = false;

	UFUNCTION(BlueprintPure, Category = "Torch")
	bool IsTorchOn() const
	{
		return bTorchOn;
	}

	float GetTorchLightRadius() const
	{
		return TorchLightRadius;
	}

	UPROPERTY(BlueprintReadOnly, Category = "Movement|Sprint")
	bool bIsSprinting = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement|Sprint")
	float WalkSpeed = 500.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement|Sprint")
	float SprintSpeed = 900.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Movement|Stamina")
	float MaxStamina = 100.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement|Stamina")
	float CurrentStamina = 100.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Movement|Stamina")
	float StaminaDrainRate = 25.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Movement|Stamina")
	float StaminaRegenRate = 15.0f;

private:
	bool bWantsToSprint = false;
	void StopSprinting();
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> TorchFlameMID = nullptr;
};
