# FRANKFURT LIFE – Smartphone, Inventar, Musik und Fahrzeug-Assets

**Status:** Umsetzungsplan / Design-Spezifikation. Die Einträge in der Gameplay-JSON sind noch keine fertigen Unreal-Laufzeitsysteme.

## Smartphone

Geplante UMG-Oberfläche mit App-Raster, Benachrichtigungen, Uhr, Akkuanzeige, Schnellzugriff und anpassbarem Hintergrund. Apps: Karte, ÖPNV, Tickets, Bank, Jobs, Nachrichten, Fahrzeug, Autohaus, Personalisieren, Stadtmeldung, Einstellungen, Musik und Inventar. App-Daten sollen aus gemeinsamen Spielsystemen kommen, nicht aus voneinander getrennten Kopien.

## Inventar

- Rasteransicht mit Kategorien, Suche und Sortierung.
- Gegenstandsdetails, Stapelung nur bei geeigneten Gegenständen und Kapazitätsanzeige.
- Questgegenstände bleiben während aktiver Missionen geschützt.
- Speichern und Laden pro Spielprofil.
- Gegenstände sind Spielobjekte; keine realweltlichen Anleitungen für gefährliche Gegenstände.

## Musik und Audio

- Musikplayer mit fiktiven Radiosendern und Wiedergabelisten.
- Lautstärke für Musik, Dialoge, Fahrzeuge, Umgebung und UI getrennt.
- Musik wird während wichtiger Dialoge automatisch leiser.
- Fahrzeugradio mit Innenraumfilter und Übergängen beim Ein- und Aussteigen.
- Nur eigens komponierte oder passend lizenzierte Musik in Builds verwenden. Keine kommerziellen Songs ohne entsprechende Rechte.

## Fahrzeug-Schadensmodell

Zonen pro Fahrzeug: Stoßfänger, Motorhaube, Türen, Dach, Spiegel, Fenster, Leuchten und Räder. Je nach unterstütztem Modell: Kratzer, Lackschäden, abgestufte Dellen, Glaszustände, ablösbare kosmetische Teile sowie Auswirkungen auf Licht und Fahrverhalten. Werkstätten reparieren sichtbare und funktionale Schäden. Jedes Fahrzeug benötigt dafür passende Meshes, Materialzustände, Kollisionsaufbau und Tests; nicht jedes beliebige Modell unterstützt dieselbe Detailtiefe.

## 3D-Modelle: Importpipeline

1. Originaldatei beschaffen und Lizenz/Weitergabe im Spiel prüfen.
2. FBX/ glTF/OBJ je nach Asset und Importer in Unreal importieren.
3. Maßstab, Pivot, UVs, Texturen und Materialeinstellungen kontrollieren.
4. Kollision und – bei fahrbaren Fahrzeugen – Physik/Rig einrichten.
5. Für Schadenszonen geeignete Mesh-Aufteilung oder Control-Rig/Deformation vorbereiten.
6. Im Level platzieren, Spawn testen und Performance messen.
7. Assetquelle, Lizenz und Änderungen dokumentieren.

Die bisherige Assetliste enthält Kandidaten und Links, keine importierten Modelldateien. Diese Änderung fügt keine externen Meshes hinzu und behauptet nicht, dass die Systeme bereits spielbar sind.

## Technische Umsetzung in Unreal

Die Oberflächen werden als UMG Widget Blueprints aufgebaut; Daten und Spiellogik gehören in wiederverwendbare Komponenten bzw. Gameplay-Systeme. Epic dokumentiert UMG für HUDs und Inventaroberflächen sowie Audio-Workflows in der UE-5.8-Dokumentation. Vor einem Release sind Editor- und Laufzeittests erforderlich.

## Nächster testbarer Meilenstein

Ein kleiner Vertical Slice: ein steuerbares Testauto mit zwei bis drei Schadenszonen, ein Inventar mit einigen ungefährlichen Testgegenständen, ein Smartphone-Menü mit funktionierenden App-Wechseln und ein Musikplayer mit eigens erstelltem Testton. Erst wenn das in UE 5.8 lokal funktioniert, wird das Muster auf weitere Assets und Apps übertragen.
