#include "FLMapWidget.h"
#include "Rendering/DrawElements.h"
#include "Styling/CoreStyle.h"

int32 UFLMapWidget::NativePaint(const FPaintArgs& Args, const FGeometry& Geometry,
    const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements,
    int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
    const FVector2D ScreenSize = Geometry.GetLocalSize();
    const FVector2D PhoneSize(FMath::Min(470.0f, ScreenSize.X * 0.90f), FMath::Min(790.0f, ScreenSize.Y * 0.92f));
    const FVector2D PhonePos = (ScreenSize - PhoneSize) * 0.5f;
    const FGeometry PhoneGeometry = Geometry.MakeChild(PhoneSize, FSlateLayoutTransform(PhonePos));
    const FVector2D Size = PhoneSize;
    const FSlateBrush* WhiteBrush = FCoreStyle::Get().GetBrush("WhiteBrush");
    const FLinearColor Panel(0.025f, 0.045f, 0.055f, 0.96f);
    FSlateDrawElement::MakeBox(OutDrawElements, LayerId, Geometry.ToPaintGeometry(),
        WhiteBrush, ESlateDrawEffect::None, FLinearColor(0.0f,0.0f,0.0f,0.62f));
    FSlateDrawElement::MakeBox(OutDrawElements, LayerId + 1,
        Geometry.ToPaintGeometry(PhonePos, PhoneSize), WhiteBrush,
        ESlateDrawEffect::None, FLinearColor(0.008f,0.012f,0.016f,1.0f));
    FSlateDrawElement::MakeBox(OutDrawElements, LayerId + 2,
        PhoneGeometry.ToPaintGeometry(FVector2D(9,9), PhoneSize - FVector2D(18,18)),
        WhiteBrush, ESlateDrawEffect::None, Panel);

    const FVector2D Origin(Size.X * 0.08f, Size.Y * 0.16f);
    const FVector2D MapSize(Size.X * 0.84f, Size.Y * 0.72f);
    auto P = [&](float X, float Y) { return Origin + FVector2D(X * MapSize.X, Y * MapSize.Y); };

    // Water / river and marina inlet.
    TArray<FVector2D> Water = { P(0.00f,0.70f), P(0.18f,0.62f), P(0.34f,0.68f),
        P(0.48f,0.55f), P(0.62f,0.58f), P(0.78f,0.43f), P(1.00f,0.39f) };
    FSlateDrawElement::MakeLines(OutDrawElements, LayerId + 1, PhoneGeometry.ToPaintGeometry(),
        Water, ESlateDrawEffect::None, FLinearColor(0.04f,0.30f,0.42f), true, 18.0f);

    const FLinearColor Road(0.46f,0.53f,0.56f);
    const FLinearColor MainRoad(0.88f,0.67f,0.31f);
    TArray<TArray<FVector2D>> Roads;
    Roads.Add({P(0.02f,0.18f),P(0.28f,0.28f),P(0.52f,0.22f),P(0.98f,0.12f)});
    Roads.Add({P(0.08f,0.92f),P(0.24f,0.72f),P(0.42f,0.48f),P(0.62f,0.30f),P(0.90f,0.08f)});
    Roads.Add({P(0.12f,0.05f),P(0.28f,0.30f),P(0.46f,0.52f),P(0.72f,0.78f),P(0.94f,0.96f)});
    Roads.Add({P(0.02f,0.44f),P(0.30f,0.40f),P(0.58f,0.45f),P(0.96f,0.58f)});
    Roads.Add({P(0.18f,0.98f),P(0.36f,0.76f),P(0.58f,0.66f),P(0.84f,0.68f)});
    for (int32 I = 0; I < Roads.Num(); ++I)
        FSlateDrawElement::MakeLines(OutDrawElements, LayerId + 2, PhoneGeometry.ToPaintGeometry(),
            Roads[I], ESlateDrawEffect::None, I == 1 ? MainRoad : Road, true, I == 1 ? 7.0f : 4.0f);

    const FSlateFontInfo HeaderFont = FCoreStyle::GetDefaultFontStyle("Bold", 24);
    const FSlateFontInfo LabelFont = FCoreStyle::GetDefaultFontStyle("Bold", 13);
    FSlateDrawElement::MakeText(OutDrawElements, LayerId + 3, PhoneGeometry.ToPaintGeometry(
        FVector2D(Size.X * 0.07f, Size.Y * 0.035f), FVector2D(1,1)),
        FText::FromString(TEXT("CITYNAV  //  FRANKFURT LIFE")), HeaderFont,
        ESlateDrawEffect::None, FLinearColor(0.90f,0.95f,0.96f));
    FSlateDrawElement::MakeText(OutDrawElements, LayerId + 3, PhoneGeometry.ToPaintGeometry(
        P(0.30f,0.17f), FVector2D(1,1)), FText::FromString(TEXT("DOWNTOWN")),
        LabelFont, ESlateDrawEffect::None, FLinearColor::White);
    FSlateDrawElement::MakeText(OutDrawElements, LayerId + 3, PhoneGeometry.ToPaintGeometry(
        P(0.68f,0.78f), FVector2D(1,1)), FText::FromString(TEXT("MARINA")),
        LabelFont, ESlateDrawEffect::None, FLinearColor::White);
    FSlateDrawElement::MakeText(OutDrawElements, LayerId + 3, PhoneGeometry.ToPaintGeometry(
        P(0.08f,0.78f), FVector2D(1,1)), FText::FromString(TEXT("INDUSTRIAL")),
        LabelFont, ESlateDrawEffect::None, FLinearColor::White);

    // Player location marker.
    const FVector2D Marker = P(0.51f, 0.43f);
    FSlateDrawElement::MakeBox(OutDrawElements, LayerId + 4,
        PhoneGeometry.ToPaintGeometry(Marker - FVector2D(8,8), FVector2D(16,16)),
        WhiteBrush, ESlateDrawEffect::None, FLinearColor(0.20f,0.88f,0.98f));
    FSlateDrawElement::MakeText(OutDrawElements, LayerId + 4, PhoneGeometry.ToPaintGeometry(
        Marker + FVector2D(14,-10), FVector2D(1,1)), FText::FromString(TEXT("DU")),
        LabelFont, ESlateDrawEffect::None, FLinearColor(0.20f,0.88f,0.98f));

    FSlateDrawElement::MakeText(OutDrawElements, LayerId + 5, PhoneGeometry.ToPaintGeometry(
        FVector2D(Size.X * 0.07f, Size.Y * 0.91f), FVector2D(1,1)),
        FText::FromString(TEXT("M: SCHLIESSEN    |    KARTE: FIKTIVE SPIELWELT")),
        LabelFont, ESlateDrawEffect::None, FLinearColor(0.72f,0.80f,0.82f));
    return LayerId + 5;
}