#pragma once
#include "CoreMinimal.h"
#include "ChaosVehicleWheel.h"
#include "ErbilWheels.generated.h"

UCLASS()
class UErbilFrontWheel : public UChaosVehicleWheel
{
    GENERATED_BODY()
public:
    UErbilFrontWheel()
    {
        AxleType = EAxleType::Front;
        WheelRadius = 35.f;
        bAffectedBySteering = true;
        MaxSteerAngle = 38.f;
        bAffectedByHandbrake = false;
        FrictionForceMultiplier = 3.f;
    }
};

UCLASS()
class UErbilRearWheel : public UChaosVehicleWheel
{
    GENERATED_BODY()
public:
    UErbilRearWheel()
    {
        AxleType = EAxleType::Rear;
        WheelRadius = 35.f;
        bAffectedByEngine = true;
        bAffectedByHandbrake = true;
        bAffectedBySteering = false;
        FrictionForceMultiplier = 3.f;
    }
};
