# FRANKFURT LIFE — 3D-Assetliste: Fahrräder und E-Scooter

**Status:** Recherche- und Importliste. Diese Modelle wurden noch nicht heruntergeladen, lizenziert, in Unreal importiert oder im Spiel getestet. Die Links führen zu den jeweiligen Anbieterseiten.

## Kostenlose Startkandidaten

| Asset | Typ | Bekannte Angaben | Einschätzung |
|---|---|---|---|
| [Bicycle — FREE Optimized Game Prop (Fab)](https://www.fab.com/listings/a0edc668-0d60-48d7-805f-8ff72b3d608e) | Fahrrad | Kostenloser FBX-Game-Prop, Texturen laut Listing enthalten | Guter erster Import-/Materialtest; keine Fahrphysik zugesichert. |
| [Electric Scooter — Static Urban Prop (Fab)](https://www.fab.com/listings/4df747e3-27df-4e9e-9feb-9bb413c96621) | E-Scooter | Kostenlos, FBX/OBJ, PBR-Texturen; statisches Modell | Für abgestellte Roller und Straßenkulisse; nicht als fahrbar behandeln. |
| [Electric Scooter (Fab)](https://www.fab.com/listings/2786e801-87b3-46ad-816b-6696e21ce184) | E-Scooter | Kostenloses Low-Poly-Modell laut Listing | Nur als Platzhalter/Distanzobjekt; passt nicht automatisch zum fotorealistischen Nahbereich. |
| [Bicycle Collection — Mint](https://mint.gg/free-3d-models/for/unreal-engine/collection/bicycles) | Fahrräder | Seite listet 12 CC0-Fahrradmodelle in GLB/FBX/OBJ u. a. | Lizenz je Einzelmodell vor Verwendung prüfen; gute Vielfalt für Stadt-, Cargo-, BMX- und E-Bikes. |

## Zusätzliche Qualitätskandidaten — erst Lizenz und Kompatibilität prüfen

- [Electric Bike mit Control Rig (Fab)](https://www.fab.com/listings/c403aa9a-6304-45a6-8503-10a18510f214): laut Beschreibung 8.226 Tris, 4K-Texturen und dynamische Radrotation. Preis/Lizenz und UE-5.8.4-Kompatibilität vor Import prüfen.
- [Electric Scooter — Fab](https://www.fab.com/listings/04c4f57a-cb81-45a0-afee-5bdfb9082958): enthält laut Beschreibung ein Blueprint und getrennte Bauteile, ist aber ausdrücklich **nicht fahrbar**. Eignet sich als Ausgangspunkt für ein eigenes Fahr-Blueprint, nicht als fertiges Fahrzeug.
- [Cyclists Animated — Bundle (Fab)](https://www.fab.com/listings/133b33fd-3b7c-4185-ba7f-dbe31ab6ffa3): animierte Radfahrer und Fahrräder; Lizenz, Preis, Rig und UE-Version prüfen.

## Import- und Qualitätscheck

1. Anbieter-Seite öffnen und Lizenz/Preis/Engine-Version prüfen. Bei Fab-Assets über das eigene Konto zur Bibliothek hinzufügen und über den Epic Launcher/Unreal-Workflow installieren.
2. Zuerst in einem separaten UE-5.8.4-Testprojekt importieren. Nicht ungeprüft in das Hauptprojekt übernehmen.
3. Maßstab, Pivot, Achsen, Materialslots, Texturen, Kollision, LODs und Nanite-Eignung prüfen.
4. Ein statisches Mesh ist noch kein fahrbares Fahrzeug. Für Fahrbarkeit braucht es ein passendes Pawn-/Vehicle-Blueprint, Eingaben, Radrotation, Lenkung, Physik, Kamera, Audio und SaveGame-Integration.
5. Nur nach erfolgreichem Test in FrankfurtLife migrieren und im Asset-Inventar mit Quelle, Lizenz, Version und Teststatus dokumentieren.

## Zielklassen für die Stadt

- City-/Trekkingrad, Rennrad, Mountainbike, BMX, Faltrad, Lastenrad.
- E-Bike und E-Lastenrad.
- Steh-E-Scooter, Leihroller und abgestellte/gefaltete Varianten.
- Fahrradständer, Roller-Abstellflächen, Ladepunkte und Reparaturständer.

**Realismus-Hinweis:** Die 100 unterschiedlichen Pkw-Modelle bleiben ein eigenes Ziel. Fahrräder und E-Scooter kommen zusätzlich dazu und werden nicht als Pkw-Modelle mitgezählt. Zunächst reichen wenige hochwertige Modelle, die korrekt skaliert, beleuchtet und in der Welt platziert sind.
