# CITYNAV – Ingame-Karte

CITYNAV ist eine vollständig fiktive Navigations-App für FRANKFURT LIFE. Sie verwendet weder Google-Maps-Branding noch echte Google-Kartendaten.

## Aktueller Prototyp
- Mit **M** wird die Kartenansicht geöffnet und geschlossen.
- Die Ansicht zeigt stilisierte Straßen, Wasser, Stadtteil-Beschriftungen und einen Spieler-Marker.
- Während die Karte geöffnet ist, sind Bewegung und Blicksteuerung gesperrt.
- **WASD** bewegt die Spielfigur, Maus steuert die Kamera und **E** ist die Interaktionstaste.

## Unreal Engine
Das Projekt ist ein C++-Projekt für Unreal Engine 5.8. Öffne `FrankfurtLife.uproject`, lasse die C++-Module durch Unreal/Visual Studio bauen und starte anschließend Play im Editor.

## Noch nicht enthalten
Die Karte ist derzeit eine gezeichnete UI-Prototyp-Ansicht und noch keine dynamische GPS-/Wegfindungs-Karte. Es gibt noch keine echte Smartphone-Hülle, Zielsuche, Routenberechnung, Live-Verkehrsdaten oder vollständig begehbare Stadt. Der Marker ist aktuell eine Demo-Position und folgt noch nicht der Spielfigur.
