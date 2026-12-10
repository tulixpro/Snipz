# FRANKFURT LIFE – geprüfte 3D-Asset-Quellen

Diese Liste dokumentiert externe Modelle, deren Quellseiten eine CC0-Lizenz ausweisen. Vor dem Einbau in einen Release müssen die Originaldateien samt eingebetteten Materialien und Lizenzhinweisen lokal übernommen und im Spiel getestet werden.

| Asset | Quelle | Format / Zweck | Lizenz laut Quellseite | Status |
|---|---|---|---|---|
| Ambulance (Box-body) | https://tevy.dev/models/ambulance | GLB, LOD0–LOD2; Rettungsfahrzeug | CC0 1.0 | Quelle geprüft, Datei noch nicht ins Repository importiert |
| Ambulance (compact) | https://models.codelove.in/models/car-kit-ambulance/ | GLB; leichtes Prototyp-Fahrzeug | CC0 1.0 | Quelle geprüft, Datei noch nicht ins Repository importiert |
| City Kit (Roads) | https://kenney-assets.itch.io/city-kit-roads | glTF/OBJ/FBX; Straßen, separate Barrieren, Lichtmasten, Baustellenzäune | CC0 1.0 | Quelle geprüft, Paket noch nicht ins Repository importiert |
| Poly Haven Library | https://polyhaven.com/models | 3D-Modelle und Materialien | CC0 | Bibliothek/Lizenz geprüft; einzelne passende Modelle müssen noch ausgewählt werden |
| Weitere Rettungswagen | https://mint.gg/free-3d-models/collection/medical-and-healthcare | Box-Ambulanz, Offroad-Ambulanz, Paramedic-SUV, roter Rettungswagen, Vintage-Ambulanz, Sanitäter-Figuren | CC0 1.0 laut Sammlung | Quellen geprüft; Einzelmodelle noch nicht importiert |
| Rettungsfahrzeuge | https://mint.gg/free-3d-models/collection/emergency-service-vehicles | Rettungswagen, Feuerwehrfahrzeuge, Abschleppwagen und kommunale Fahrzeuge | CC0 1.0 laut Sammlung | Sammlung geprüft; passende Einzelmodelle noch auszuwählen |
| Stadtmodelle | https://mint.gg/free-3d-models/collection/city | Wohnhäuser, Bürogebäude, Geschäfte, Bahnhof, Krankenhaus, Haltestellen und Stadtblöcke | CC0 1.0 laut Sammlung | Sammlung geprüft; Frankfurt-spezifische Modelle müssen angepasst werden |
| Straßenmöblierung | https://www.innerscene.com/tools/library/3d-parts/sidewalk-and-street-furniture-kit-1d4f6cc5 | Gehweg, Ampeln, Laternen, Bank, Poller, Bushaltestelle, Kiosk, Hydrant | CC0 laut Quellseite | Einzelnes GLB noch nicht importiert |
| Stadt-Requisiten | https://mint.gg/free-3d-models/collection/street-furniture-and-city-props | Straßensperren, Ampeln, Laternen, Bänke, Mülleimer und Poller | CC0 1.0 laut Sammlung | Modelle noch nicht importiert |

## Einbauanforderungen

- GLB/glTF bevorzugen, Materialien und Texturen erhalten.
- Maßstab und Achsen beim Import prüfen; Fahrzeugmodelle auf plausible Abmessungen normieren.
- Für Fahrzeuge LODs verwenden, wenn verfügbar.
- Kollisionen getrennt von sichtbarer Geometrie halten.
- Asset-Dateien erst nach erfolgreichem Importtest in den Build aufnehmen.
- Quellen und Lizenznachweise bei jedem Asset im Manifest ergänzen.

## Wichtiger Projektstatus

Die obigen Einträge sind geprüfte Bezugsquellen, keine Behauptung, dass die Modelle bereits heruntergeladen oder im Spiel eingebaut wurden. Der aktuelle NativeEngine-Prototyp rendert weiterhin überwiegend prozedurale Platzhaltergeometrie. Ein GLB-Importpfad und die Integration der echten Modelle sind noch Arbeitsschritte.

## Geplante Modellvarianten

Für die Rettungsdienst-Flotte sollen unterschiedliche Silhouetten und Aufgaben genutzt werden: Kastenwagen-Rettungswagen, großer Koffer-Rettungswagen, kompakter Notfallwagen/SUV und ein älteres Einsatzfahrzeug für Nebenrollen. Dazu kommen Feuerwehr-/Abschlepp- und Stadtservice-Fahrzeuge, Busse, Taxis und private Autos. Die genannten Sammlungen enthalten teilweise solche Modelle; jede einzelne Download-Seite wird vor Import erneut auf Lizenz, Format, Maßstab und Qualität geprüft.

Für Frankfurt-spezifische Gebäude (z. B. Hauptbahnhof, Messe, EZB, Skyline und markante Main-Brücken) werden generische Assets nicht als exakte Originale ausgegeben: Sie müssen anhand eigener, rechtlich nutzbarer Referenzen angepasst oder eigens modelliert werden.
