#include "FLPlayerCharacter.h"
#include "FLMapWidget.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"

AFLPlayerCharacter::AFLPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;
    bUseControllerRotationYaw = true;
    GetCharacterMovement()->bOrientRotationToMovement = false;
}

void AFLPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis("MoveForward", this, &AFLPlayerCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &AFLPlayerCharacter::MoveRight);
    PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);
    PlayerInputComponent->BindAxis("LookUp", this, &APawn::AddControllerPitchInput);
    PlayerInputComponent->BindAction("Interact", IE_Pressed, this, &AFLPlayerCharacter::Interact);
    PlayerInputComponent->BindAction("OpenMap", IE_Pressed, this, &AFLPlayerCharacter::ToggleMap);
}

void AFLPlayerCharacter::MoveForward(float Value)
{
    if (Controller && !bMapOpen && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
        AddMovementInput(GetActorForwardVector(), Value);
}

void AFLPlayerCharacter::MoveRight(float Value)
{
    if (Controller && !bMapOpen && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
        AddMovementInput(GetActorRightVector(), Value);
}

void AFLPlayerCharacter::Interact()
{
    if (bMapOpen || !FirstPersonCamera || !GetWorld()) return;
    const FVector Start = FirstPersonCamera->GetComponentLocation();
    const FVector End = Start + FirstPersonCamera->GetForwardVector() * InteractionDistance;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(FLInteraction), false, this);
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
    {
        if (AActor* Target = Hit.GetActor())
            Target->CallFunctionByNameWithArguments(TEXT("OnPlayerInteract"), *GLog, nullptr, true);
    }
}

void AFLPlayerCharacter::ToggleMap()
{
    APlayerController* PC = Cast<APlayerController>(Controller);
    if (!PC) return;
    if (!MapWidget)
        MapWidget = CreateWidget<UFLMapWidget>(PC, UFLMapWidget::StaticClass());
    if (!MapWidget) return;

    bMapOpen = !bMapOpen;
    if (bMapOpen)
    {
        MapWidget->AddToViewport(100);
        PC->SetIgnoreLookInput(true);
        PC->SetIgnoreMoveInput(true);
        PC->bShowMouseCursor = true;
        FInputModeGameAndUI Mode;
        Mode.SetHideCursorDuringCapture(false);
        PC->SetInputMode(Mode);
    }
    else
    {
        MapWidget->RemoveFromParent();
        PC->SetIgnoreLookInput(false);
        PC->SetIgnoreMoveInput(false);
        PC->bShowMouseCursor = false;
        PC->SetInputMode(FInputModeGameOnly());
    }
}