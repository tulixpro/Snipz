# FRANKFURT LIFE — realistischer Stadtbau (Deutsch)

## Zielbild
Eine eigene, Frankfurt-inspirierte Stadt mit Mainufer, Skyline, Altstadt, Hafen/Logistik, Wohnvierteln, Gewerbe, Bahntrasse und Außenbezirken. Die Stadt soll wie eine zusammenhängende Spielwelt wirken, nicht wie eine Ansammlung einzelner Testwürfel.

## 1. Echte Asset-Basis
Das offizielle Epic-Projekt **City Sample** ist eine technische Referenz für große Städte. Es enthält Stadtgebäude, Fahrzeuge und Menschenmengen und demonstriert unter anderem World Partition, Nanite, Lumen, Chaos und Mass AI. Die UE-5.8-Fassung enthält zusätzliche PCG-Stadtbau-Beispiele.

- Fab-Seite: https://www.fab.com/listings/4898e707-7855-404b-af0e-a505ee690e68
- UE-5.8-Update: https://www.unrealengine.com/learning/city-sample-gets-a-major-update-with-pcg-and-unreal-mcp-workflows
- Epic-Doku zu kostenlosem Fab-Content: https://dev.epicgames.com/documentation/en-us/unreal-engine/free-epic-games-content-for-unreal-engine

City Sample zuerst separat herunterladen und öffnen. Nicht ungeprüft über das FRANKFURT-LIFE-Projekt kopieren. In Fab bei jedem Paket Engine-Version, Lizenz und Nutzungsrechte prüfen. Assets per Unreal Content Browser migrieren, damit Abhängigkeiten erhalten bleiben.

## 2. Frankfurt-Spielwelt in Zonen planen
- Innenstadt: Skyline, Plätze, Geschäftsstraßen, Altstadt-inspirierte Gassen.
- Mainufer: Promenade, Uferstraßen, Brücken, Anlegestellen.
- Hafen: Wasserbecken, Kais, Lagerhallen, Kräne als Kulisse, Zufahrten.
- Bahn: Hauptbahnhof-inspirierter Knoten, S-Bahn-/Regionalbahn-Strecke, Haltepunkte und Wartungsbereich.
- Wohnen: Blockrandbebauung, Höfe, Parks, Schulen und kleine Läden.
- Gewerbe: Werkstätten, Lieferhöfe und Logistik.
- Stadtrand: Einfamilienhäuser, Felder, Waldstücke und Autobahnanschlüsse.

Straßengeometrie und Gebäude müssen auf ein gemeinsames Maßsystem, befahrbare Radien, Gehwege, Querungen und Streaming-Zellen abgestimmt werden.

## 3. Funktionen einzeln als Vertical Slice bauen
Zuerst nur ein kleiner, hochwertiger Bezirk:
- ein begehbarer Laden mit Tür, Innenraum, Kasse und Interaktionspunkten;
- eine Kreuzung mit Fußgängerampel und Fahrzeugampel samt Zustandsautomat;
- ein kurzer Bahnabschnitt mit Bahnsteig und Zug-Testfahrt;
- ein Hafenabschnitt mit Wasser, Kai, Lagerhalle und befahrbarer Straße;
- ein Regen-Test mit Wetness-Material, Pfützen-Decals und Reflexionen.

Erst wenn dieser Ausschnitt in Unreal zuverlässig funktioniert und gespeichert wurde, die Welt vergrößern.

## 4. Regen und Spiegelungen
Für nasse Straßen braucht es mehr als einen blauen Boden: Material-Parameter für Rauheit/Reflexion, Wetness-Masken, Pfützen-Decals, passende Beleuchtung und Lumen/Reflections-Einstellungen. Regenpartikel allein machen den Boden nicht nass. Qualität muss in Bewegung und bei verschiedenen Tageszeiten geprüft werden.

## 5. Ampeln und Stoppschilder
Ampeln brauchen einen eindeutigen Zustandsautomaten (Rot → Rot/Gelb → Grün → Gelb → Rot), Kreuzungszuordnung und Fußgängerphasen. Stoppschilder brauchen Haltelinie und Vorfahrtslogik. Das ist Gameplay-/Verkehrslogik, kein bloßes Deko-Modell.

## 6. Prüfung vor jedem Ausbau
1. Projekt in UE 5.8.4 öffnen.
2. Output Log auf Python-, Asset- und Blueprint-Fehler prüfen.
3. Level speichern, schließen und erneut öffnen.
4. Play-in-Editor testen: Kollision, Beleuchtung, Streaming, Interaktionen.
5. Statistiken/Profiler prüfen und auf der Zielhardware messen.
6. Screenshots von Übersicht, Straßenniveau, Hafen und Innenraum dokumentieren.

Ein grüner Editor-Viewport allein ist kein vollständiger Test. Dieses Repository kann den Unreal Editor nicht fernsteuern; die Tests müssen auf dem PC des Entwicklers ausgeführt werden.


## 7. Lebendige Bevölkerung, Verkehr und Fahrzeugflotte

### Menschen und NPCs
- Eine Auswahl unterschiedlicher, wiedererkennbarer Stadtbewohner statt vieler identischer Klone: verschiedene Altersgruppen erwachsener Figuren, Frisuren, Kleidung, Berufe und Animationen.
- Nahbereich: detaillierte, voll animierte NPCs mit Gesprächen und Interaktionen.
- Mittel-/Fernbereich: vereinfachte Crowd-Varianten mit LOD, damit die Stadt nicht für jeden Passanten maximale Rechenleistung benötigt.
- Tagesabläufe und Rollen: Pendler, Fahrgäste, Ladenpersonal, Lieferdienste, Bus-/Bahnpersonal und Fußgänger.
- Crowd-Systeme und MetaHuman-Crowds sind in der Unreal-Dokumentation als experimentell beschrieben; vor einem größeren Einsatz müssen sie in UE 5.8.4 getestet werden.

### Fahrzeuge — Zielbild, kein bereits vorhandener Bestand
Ziel ist eine abwechslungsreiche Flotte mit ungefähr **100 sichtbaren Verkehrsfahrzeugen gleichzeitig** in einem passenden Testgebiet (fahrende und geparkte Fahrzeuge zusammen). Das bedeutet ausdrücklich nicht 100 vollständig einzigartige, hochdetaillierte Fahrzeugmodelle.

Geplante Kategorien:
- mehrere Pkw-Formen und Ausstattungsvarianten;
- Elektroautos und Fahrzeuge mit Verbrennungsmotor;
- Lieferwagen und leichte Nutzfahrzeuge;
- Lkw und Sattelzüge;
- unterschiedliche Stadt- und Regionalbusse;
- Motorräder und Motorroller;
- Einsatz-, Service- und kommunale Fahrzeuge.

Für einen ersten Meilenstein reichen wenige saubere, lizenzierte Basismodelle pro Kategorie. Varianten entstehen über Lackierungen, Kennzeichen, Räder und kleine Ausstattungsunterschiede. Spielerfahrzeuge und nahe Verkehrsteilnehmer bekommen detailliertere Physik; weit entfernte Fahrzeuge werden vereinfacht simuliert oder dargestellt. Die tatsächliche Zahl muss auf der Zielhardware gemessen werden.

### Bahnnetz
- Mehrere Bahnhöfe und kleinere Haltepunkte mit Bahnsteigen, Zugängen, Anzeigen und Beleuchtung.
- Ein klar abgegrenzter erster Streckenabschnitt mit fahrplanbasierten Zugbewegungen.
- Später getrennte Linien für S-Bahn-/Regionalverkehr und Güterverkehr als Spielwelt-Kulisse.
- Zuggeräusche: Rollgeräusch, Motor/Antrieb, Bremsen, Türen, Warntöne, Bahnhofsdurchsagen und Umgebungsatmosphäre. Nur selbst erstellte oder passend lizenzierte Audioaufnahmen verwenden.
- Fahrgäste können an einem späteren Meilenstein ein- und aussteigen; das benötigt eigene Tür-, Haltepunkt- und Passagierlogik.

### Audio und Stadtleben
- Räumliche Geräusche je Zone: Innenstadt, Hafen, Park, Bahnhof, Straßenverkehr und Geschäfte.
- Fahrzeugklang passend zu Fahrzeugtyp und Geschwindigkeit; Elektrofahrzeuge bekommen ein eigenes Klangbild.
- Bahnhofsdurchsagen und Fahrgastgeräusche nur mit eigens erstellten oder lizenzierten Aufnahmen.
- Geräusche dynamisch streamen und begrenzen, damit nicht alle Quellen gleichzeitig aktiv sind.

### Performance-Regel
Die Zielgröße von etwa 100 sichtbaren Fahrzeugen und vielen Passanten ist ein Entwicklungsziel, kein FPS-Versprechen. LODs, Instancing, Streaming, Spawn-Distanzen, vereinfachte Fernsimulation und Profiling sind Pflicht. Die endgültige Verkehrsdichte wird erst nach Messungen auf der Zielhardware festgelegt.
