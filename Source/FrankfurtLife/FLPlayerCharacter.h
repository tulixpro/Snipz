#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FLPlayerCharacter.generated.h"

class UCameraComponent;
class UFLMapWidget;

UCLASS()
class FRANKFURTLIFE_API AFLPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AFLPlayerCharacter();

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Interact();
    void ToggleMap();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> FirstPersonCamera;

    UPROPERTY(EditAnywhere, Category="Interaction")
    float InteractionDistance = 350.0f;

    UPROPERTY()
    TObjectPtr<UFLMapWidget> MapWidget;

    bool bMapOpen = false;
};