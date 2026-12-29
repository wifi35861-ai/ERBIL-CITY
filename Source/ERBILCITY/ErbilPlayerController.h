
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ErbilPlayerController.generated.h"

UCLASS()
class ERBILDRIVING_API AErbilPlayerController
    : public APlayerController
{
    GENERATED_BODY()

public:
    AErbilPlayerController();

protected:
    virtual void BeginPlay() override;
};
