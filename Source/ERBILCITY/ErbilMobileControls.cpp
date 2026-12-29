
#include "ErbilMobileControls.h"

void UErbilMobileControls::SetSteering(float Value)
{
    SteeringValue = FMath::Clamp(Value, -1.0f, 1.0f);
}

void UErbilMobileControls::SetThrottle(float Value)
{
    ThrottleValue = FMath::Clamp(Value, 0.0f, 1.0f);
}

void UErbilMobileControls::SetBrake(float Value)
{
    BrakeValue = FMath::Clamp(Value, 0.0f, 1.0f);
}

void UErbilMobileControls::ResetControls()
{
    SteeringValue = 0.0f;
    ThrottleValue = 0.0f;
    BrakeValue = 0.0f;
}
