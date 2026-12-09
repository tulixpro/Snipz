#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FLMapWidget.generated.h"

/** Fictional in-game navigation screen. No Google Maps data or branding is used. */
UCLASS()
class FRANKFURTLIFE_API UFLMapWidget : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual int32 NativePaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry,
        const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements,
        int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;
};