
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ErbilMobileControls.generated.h"

UCLASS()
class ERBILDRIVING_API UErbilMobileControls
    : public UUserWidget
{
    GENERATED_BODY()

public:

    UFUNCTION(BlueprintCallable, Category="Mobile Controls")
    void SetSteering(float Value);

    UFUNCTION(BlueprintCallable, Category="Mobile Controls")
    void SetThrottle(float Value);

    UFUNCTION(BlueprintCallable, Category="Mobile Controls")
    void SetBrake(float Value);

    UFUNCTION(BlueprintCallable, Category="Mobile Controls")
    void ResetControls();

    UPROPERTY(BlueprintReadOnly, Category="Mobile Controls")
    float SteeringValue = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category="Mobile Controls")
    float ThrottleValue = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category="Mobile Controls")
    float BrakeValue = 0.0f;
};
