#pragma once
#include "CoreMinimal.h"
#include "WheeledVehiclePawn.h"
#include "ErbilCar.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

UCLASS()
class AErbilCar : public AWheeledVehiclePawn
{
    GENERATED_BODY()
public:
    AErbilCar(const FObjectInitializer& ObjectInitializer);
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;

    UFUNCTION(BlueprintPure, Category="Car")
    float GetSpeedKmh() const;

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<USpringArmComponent> Arm;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<UCameraComponent> ChaseCamera;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) TObjectPtr<UCameraComponent> CockpitCamera;

private:
    UPROPERTY() TObjectPtr<UInputMappingContext> Mapping;
    UPROPERTY() TObjectPtr<UInputAction> DriveAction;
    UPROPERTY() TObjectPtr<UInputAction> SteerAction;
    UPROPERTY() TObjectPtr<UInputAction> HandbrakeAction;
    UPROPERTY() TObjectPtr<UInputAction> CameraAction;

    class UChaosWheeledVehicleMovementComponent* Movement() const;
    void Drive(const FInputActionValue& Value);
    void Steer(const FInputActionValue& Value);
    void Handbrake(const FInputActionValue& Value);
    void SwitchCamera();
};
