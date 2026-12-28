#include "ErbilCar.h"
#include "ErbilWheels.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/PlayerController.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"

AErbilCar::AErbilCar(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    Arm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Arm"));
    Arm->SetupAttachment(GetMesh());
    Arm->TargetArmLength = 600.f;
    Arm->SocketOffset = FVector(0.f, 0.f, 180.f);
    Arm->bEnableCameraLag = true;
    Arm->bInheritPitch = false;
    Arm->bInheritRoll = false;

    ChaseCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("Chase"));
    ChaseCamera->SetupAttachment(Arm);

    // Adjust the position in the Blueprint to fit your car model.
    CockpitCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("Cockpit"));
    CockpitCamera->SetupAttachment(GetMesh());
    CockpitCamera->SetRelativeLocation(FVector(10.f, -35.f, 120.f));
    CockpitCamera->SetAutoActivate(false);

    GetMesh()->SetSimulatePhysics(true);

    UChaosWheeledVehicleMovementComponent* Move = Movement();
    Move->WheelSetups.SetNum(4);
    const TCHAR* Bones[4] = { TEXT("Phys_Wheel_FL"), TEXT("Phys_Wheel_FR"),
                              TEXT("Phys_Wheel_BL"), TEXT("Phys_Wheel_BR") };
    for (int32 i = 0; i < 4; ++i)
    {
        Move->WheelSetups[i].WheelClass = i < 2
            ? UErbilFrontWheel::StaticClass() : UErbilRearWheel::StaticClass();
        Move->WheelSetups[i].BoneName = Bones[i];
    }

    Move->EngineSetup.MaxTorque = 500.f;
    Move->EngineSetup.MaxRPM = 7000.f;
    FRichCurve* Torque = Move->EngineSetup.TorqueCurve.GetRichCurve();
    Torque->Reset();
    Torque->AddKey(0.f, 0.6f);
    Torque->AddKey(4000.f, 1.f);
    Torque->AddKey(7000.f, 0.8f);
    Move->TransmissionSetup.bUseAutomaticGears = true;
    Move->DifferentialSetup.DifferentialType = EVehicleDifferential::RearWheelDrive;
}

UChaosWheeledVehicleMovementComponent* AErbilCar::Movement() const
{
    return CastChecked<UChaosWheeledVehicleMovementComponent>(GetVehicleMovementComponent());
}

float AErbilCar::GetSpeedKmh() const
{
    return Movement()->GetForwardSpeed() * 0.036f; // cm/s to km/h
}

void AErbilCar::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);

    // Input assets are created in code, so no .uasset files are needed.
    Mapping = NewObject<UInputMappingContext>(this);
    auto Make = [this](EInputActionValueType Type)
    {
        UInputAction* Action = NewObject<UInputAction>(this);
        Action->ValueType = Type;
        return Action;
    };
    DriveAction = Make(EInputActionValueType::Axis1D);
    SteerAction = Make(EInputActionValueType::Axis1D);
    HandbrakeAction = Make(EInputActionValueType::Boolean);
    CameraAction = Make(EInputActionValueType::Boolean);

    auto Negative = [this](UInputAction* Action, FKey Key)
    {
        FEnhancedActionKeyMapping& Map = Mapping->MapKey(Action, Key);
        Map.Modifiers.Add(NewObject<UInputModifierNegate>(this));
    };
    Mapping->MapKey(DriveAction, EKeys::W);
    Negative(DriveAction, EKeys::S);
    Mapping->MapKey(DriveAction, EKeys::Gamepad_LeftY);   // touch joystick
    Mapping->MapKey(SteerAction, EKeys::D);
    Negative(SteerAction, EKeys::A);
    Mapping->MapKey(SteerAction, EKeys::Gamepad_LeftX);   // touch joystick
    Mapping->MapKey(HandbrakeAction, EKeys::SpaceBar);
    Mapping->MapKey(CameraAction, EKeys::C);

    if (const APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (auto* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(Mapping, 0);
        }
    }

    UEnhancedInputComponent* Enhanced = CastChecked<UEnhancedInputComponent>(Input);
    for (ETriggerEvent Event : { ETriggerEvent::Triggered, ETriggerEvent::Completed })
    {
        Enhanced->BindAction(DriveAction, Event, this, &AErbilCar::Drive);
        Enhanced->BindAction(SteerAction, Event, this, &AErbilCar::Steer);
        Enhanced->BindAction(HandbrakeAction, Event, this, &AErbilCar::Handbrake);
    }
    Enhanced->BindAction(CameraAction, ETriggerEvent::Started, this, &AErbilCar::SwitchCamera);
}

void AErbilCar::Drive(const FInputActionValue& Value)
{
    const float Axis = Value.Get<float>();
    Movement()->SetThrottleInput(FMath::Max(Axis, 0.f));
    Movement()->SetBrakeInput(FMath::Max(-Axis, 0.f)); // also reverses when stopped
}

void AErbilCar::Steer(const FInputActionValue& Value)
{
    Movement()->SetSteeringInput(Value.Get<float>());
}

void AErbilCar::Handbrake(const FInputActionValue& Value)
{
    Movement()->SetHandbrakeInput(Value.Get<bool>());
}

void AErbilCar::SwitchCamera()
{
    const bool bToCockpit = ChaseCamera->IsActive();
    CockpitCamera->SetActive(bToCockpit);
    ChaseCamera->SetActive(!bToCockpit);
}
