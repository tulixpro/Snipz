# FRANKFURT LIFE – geprüfte 3D-Asset-Quellen

Diese Liste dokumentiert externe Modelle, deren Quellseiten eine CC0-Lizenz ausweisen. Vor dem Einbau in einen Release müssen die Originaldateien samt eingebetteten Materialien und Lizenzhinweisen lokal übernommen und im Spiel getestet werden.

| Asset | Quelle | Format / Zweck | Lizenz laut Quellseite | Status |
|---|---|---|---|---|
| Ambulance (Box-body) | https://tevy.dev/models/ambulance | GLB, LOD0–LOD2; Rettungsfahrzeug | CC0 1.0 | Quelle geprüft, Datei noch nicht ins Repository importiert |
| Ambulance (compact) | https://models.codelove.in/models/car-kit-ambulance/ | GLB; leichtes Prototyp-Fahrzeug | CC0 1.0 | Quelle geprüft, Datei noch nicht ins Repository importiert |
| City Kit (Roads) | https://kenney-assets.itch.io/city-kit-roads | glTF/OBJ/FBX; Straßen, separate Barrieren, Lichtmasten, Baustellenzäune | CC0 1.0 | Quelle geprüft, Paket noch nicht ins Repository importiert |
| Poly Haven Library | https://polyhaven.com/models | 3D-Modelle und Materialien | CC0 | Bibliothek/Lizenz geprüft; einzelne passende Modelle müssen noch ausgewählt werden |

## Einbauanforderungen

- GLB/glTF bevorzugen, Materialien und Texturen erhalten.
- Maßstab und Achsen beim Import prüfen; Fahrzeugmodelle auf plausible Abmessungen normieren.
- Für Fahrzeuge LODs verwenden, wenn verfügbar.
- Kollisionen getrennt von sichtbarer Geometrie halten.
- Asset-Dateien erst nach erfolgreichem Importtest in den Build aufnehmen.
- Quellen und Lizenznachweise bei jedem Asset im Manifest ergänzen.

## Wichtiger Projektstatus

Die obigen Einträge sind geprüfte Bezugsquellen, keine Behauptung, dass die Modelle bereits heruntergeladen oder im Spiel eingebaut wurden. Der aktuelle NativeEngine-Prototyp rendert weiterhin überwiegend prozedurale Platzhaltergeometrie. Ein GLB-Importpfad und die Integration der echten Modelle sind noch Arbeitsschritte.
