# FRANKFURT LIFE — Tutorial, Missionen, Wasser und NPC-System

**Status:** Umsetzungsplan für Unreal Engine 5.8.4. Dieses Dokument beschreibt gewünschtes Verhalten und technische Bausteine. Die Systeme sind damit noch nicht als Blueprints/C++ implementiert oder getestet.

## 1. Einstieg und Tutorial: „Ein neuer Tag“

Das Tutorial ist optional überspringbar, pausierbar und über Einstellungen erneut startbar. Hinweise erscheinen kontextbezogen und werden nach erfolgreicher Aktion ausgeblendet. Untertitel sowie Tastatur- und Controllerhinweise sind vorgesehen.

### Ablauf in sechs kurzen Abschnitten

1. **Am Hauptbahnhof ankommen:** Bewegung, Kamerawechsel, Sprinten und Interaktion lernen. Leyla wartet am Ausgang. Abschluss: den Treffpunkt erreichen.
2. **Smartphone einrichten:** Karte öffnen, Marker setzen, Nachrichten lesen und Einstellungen aufrufen. Abschluss: Route zum Kiosk markieren.
3. **Erste Fahrt:** Haltestelle finden, Abfahrtsanzeige lesen und ein fiktives Ticket mit Spielgeld kaufen. Bus nehmen und an der Zielhaltestelle aussteigen; eine Fußroute bleibt möglich.
4. **Die Stadt zu Fuß entdecken:** Ampel und Zebrastreifen kennenlernen. NPCs zeigen Blickkontakt, Ausweichen und Grüßen.
5. **Erster legaler Job:** Herr Yilmaz erklärt Lieferauftrag, Zielmarker und Aufgabenliste. Ein ungefährliches Paket zu Jonas in die Werkstatt bringen und Belohnung erhalten.
6. **Eigene Wege wählen:** Zu Fuß, mit ÖPNV oder später mit eigenem Fahrzeug weiterreisen. Danach freie Erkundung und nächster Story-Auftrag.

### Tutorial-Regeln
- Kurze, nicht blockierende Prompts; Hinweise können erneut angezeigt werden.
- Aufgabenprotokoll mit Ziel, Fortschritt und nächster Aktion.
- Falsche Route, verpasster Bus oder abgebrochene Interaktion dürfen den Spielstand nicht blockieren.
- Tutorial-Fortschritt im SaveGame speichern und nach Neustart fortsetzen.
- Untertitelgröße, UI-Skalierung, konfigurierbare Tasten, reduzierte Kameraeffekte und optionale längere Zeitfenster.

## 2. Erweiterte Missionsstruktur

Missionen werden als Datenobjekte angelegt. Jede Mission enthält ID, Kapitel, Startbedingung, Ziele, optionale Ziele, Dialoge, Belohnung, Abbruchbedingungen und SaveGame-Fortschritt.

### Kapitel 1 — Ankommen
1. **Ein neuer Tag:** Tutorial am Hauptbahnhof; Karte, Smartphone und Treffpunkt kennenlernen.
2. **Die richtige Verbindung:** Mit Leyla eine Bus-/Bahnroute planen, Ticket kaufen und am richtigen Halt aussteigen.
3. **Kleine Verspätung:** Einer Person nach einem verpassten Anschluss eine alternative Verbindung zeigen.
4. **Der erste Arbeitstag:** Einen legalen Lieferauftrag annehmen, ausführen und Bezahlung prüfen.

### Kapitel 2 — Das Viertel lebt
5. **Werkstattgeschichten:** Ein fiktives Servicefahrzeug zur Werkstatt begleiten; Fokus auf Diagnose-Minispiel und Kommunikation.
6. **Ein Laden für alle:** Herrn Yilmaz beim Sortieren einer Lieferung helfen und eine Ladenveranstaltung vorbereiten.
7. **Platz für alle:** Parkplätze, Radwege und Fußwege erkunden; Vorschläge von Bewohnern sammeln.
8. **Regen über dem Main:** Bei Regen lose Gegenstände einer Uferveranstaltung sichern und Besucher zu überdachten Bereichen lotsen.

### Kapitel 3 — Zukunft am Hafen
9. **Stimmen vom Kai:** Bewohner, Beschäftigte und Stadtplanung anhören und unterschiedliche Interessen dokumentieren.
10. **Der lange Weg:** Eine ÖPNV-Störung bewältigen, Fahrgäste informieren und alternative Verbindungen organisieren.
11. **Licht im Lagerhaus:** Nach einem fiktiven technischen Stromausfall den Bereich markieren, Personen zu einem sicheren Treffpunkt begleiten und auf Einsatzkräfte warten.
12. **Drei Entwürfe:** Zwischen Erhalt des Viertels, neuen Wohnungen und Logistik-/Arbeitsflächen abwägen. Jede Option verändert spätere Dialoge und Stadtdekoration.

### Kapitel 4 — Eine Stadt für alle
13. **Gemeinsam am Main:** Ein Nachbarschaftsfest organisieren und Aufgaben an bekannte Figuren verteilen.
14. **Die letzte Verbindung:** Einen Abend mit veränderten Fahrplänen koordinieren und Gäste zu ihren Haltestellen lotsen.
15. **Zwischen den Ufern:** Abschlusskapitel, das frühere Entscheidungen, Beziehungen und den Zustand des Hafenviertels sichtbar aufgreift.

### Missionsqualität
- Hauptziel und optionale Ziele klar unterscheiden.
- Dialoge überspringbar, aber im Journal nachlesbar.
- Ein verpasster Bus oder eine fehlgeschlagene Interaktion darf eine Mission nicht dauerhaft unlösbar machen.
- Checkpoints nach längeren Abschnitten; Belohnungen nur einmal auszahlen.
- Konsequenzen über Dialoge, zugängliche Orte, Stadtdekoration und Jobangebote ausdrücken.

## 3. Main und Hafen — glaubwürdiges Wasser

Wasser soll nicht wie eine flache blaue Fläche aussehen. Es braucht Material, Beleuchtung, Ufergeometrie, Partikeleffekte und Audio.

### Visuelle Schichten
- Wasser-Material mit PBR-Parametern: Basisfarbe, Roughness und kontrollierte Transparenz/Refraction, soweit stabil und performant.
- Zwei unterschiedlich schnelle Normal-Map-Bewegungen für überlagerte Wellen.
- Große, langsame Wellenformen für den Main; kleinere, unregelmäßige Wellen im Hafenbecken.
- Fresnel-/Blickwinkel-Effekt für wechselnde Reflexionen.
- Reflection Captures oder Lumen-Reflexionen passend zur Szene; keine übertriebene Spiegelung.
- Dezente Ufer-Schaumlinie und kleine Wellen an Pfeilern, Kaimauern und Anlegestellen.
- Regen erzeugt lokale Ring-/Ripple-Effekte; Intensität richtet sich nach Regenstärke.
- Farbton und Sichtweite reagieren auf Tageszeit und Wetter; Nebel reduziert Fernsicht.
- Hafenwasser darf etwas dunkler und ruhiger wirken als der offene Main.

### Bewegung und Interaktion
- Bojen und vertäute Boote bewegen sich langsam und subtil auf der Oberfläche.
- Wellen reagieren auf Wasserfahrzeuge nur, wenn ein entsprechendes Gameplay-System existiert.
- Uferobjekte erhalten Kontakt-/Spritz-Effekte als Niagara-Systeme; Effekte werden distanzabhängig ausgeblendet.
- Uferkanten, Geländer und sichere Wege klar gestalten.

### Audio
- Mainufer-Ambiences: ruhiges Wasser, Brückenbereich, Hafenbecken und Regen am Kai.
- Audiozonen über Trigger/Audio Volumes mit sanften Crossfades.
- Möwen, entfernte Schiffe und Stadtgeräusche sparsam und ortsabhängig mischen.
- Nur selbst erstellte oder passend lizenzierte Sounds/Musik verwenden.

### Performance und Tests
- Wasserqualität als Grafikoption: niedrig/mittel/hoch.
- Fernwasser vereinfacht rendern; teure Transparenz und Niagara-Spritzer nur in der Nähe.
- Mittag, Golden Hour, Nacht, Regen, Nebel, Kamera knapp über Wasser und Blick vom Hochhaus testen.
- Zielhardware profilen; keine FPS-Zahl versprechen, bevor gemessen wurde.

## 4. NPC-System — Menschen mit Alltag

### NPC-Grunddaten
Jeder NPC erhält eine stabile ID, Archetyp, Tagesplan, aktuelle Aufgabe, Zielort, Bewegungsmodus, Gesprächsstatus und einfache Beziehung zum Spieler. Namen und Aussehen werden aus kontrollierten Varianten gewählt, damit nicht ständig identische Figuren nebeneinander erscheinen.

### Zustandsmodell
Spawned → ChooseSchedule → TravelToDestination → PerformActivity → ReactToEvent → ResumeSchedule → Despawn/Pool

Zusätzliche Zustände:
- WaitingForTransit, Boarding, Riding, Exiting, MissedConnection
- Talking, Shopping, Working, TakingBreak
- YieldingToEmergencyVehicle, AvoidingObstacle, SeekingShelter
- EvacuatingToSafePoint für klar markierte, nicht-grafische Ereignisse

Jeder Zustandswechsel braucht Timeout und sicheren Rückfallzustand, damit NPCs nicht endlos stehen bleiben.

### Tagesabläufe und Gruppen
- Pendler: morgens zum Bahnhof, tagsüber außerhalb des Wohnviertels, abends zurück.
- Schüler/Studierende: zeitlich begrenzte Wege zu Haltestellen und Lernorten.
- Ladenpersonal: Schichtbeginn, Öffnungszeiten, Kasse, Pause und Feierabend.
- Bewohner: Einkauf, Spaziergang, Heimweg und gelegentliche Gespräche.
- Fahrgäste: Haltestelle finden, warten, einsteigen, aussteigen und bei Verspätung neu planen.
- Gruppen: kleine Gesprächsgruppen; keine komplexe Simulation für jede entfernte Crowd-Figur.

### Reaktionen auf die Welt
- Regen: Überdachung aufsuchen, Laufgeschwindigkeit leicht ändern und Aufenthaltsorte anpassen.
- Ampeln: an roten Fußgängerampeln warten, bei Grün überqueren.
- Hindernisse: anhalten, alternative NavMesh-Route suchen und bei Fehlschlag nicht blockieren.
- Verspätung: Fahrplan-App/Anzeigetafel prüfen, warten oder alternative Route wählen.
- Einsatzfahrzeuge: Platz machen und markierte Bereiche meiden.
- Spieler: Blickkontakt, Begrüßung und kurze kontextbezogene Dialoge; wiederholte Ansprache erhält Abklingzeit.
- Missionen: Nur relevante NPCs erhalten missionsspezifische Dialoge und Zustände.

### Technische Architektur
- Nahbereich: Character/AI Controller, Behavior Tree oder StateTree, NavMesh, Animation Blueprint und Interaktionskomponente.
- Mittelbereich: vereinfachte Bewegung und weniger häufige Entscheidungsupdates.
- Fernbereich: Mass Entity/ZoneGraph oder datengetriebene Crowd-Simulation; keine individuellen Tick-Updates für alle Figuren.
- NPC-Daten und Tagespläne als Data Assets/Data Tables.
- Actor Pooling, Distanz-Culling und LODs.
- Navigation mit NavMesh Bounds und Sperrzonen; nach dynamischen Sperrungen Routen neu bewerten.
- Dialogsystem getrennt von Bewegungslogik; Dialoge über IDs und lokalisierbare Textdaten.

### Qualitäts- und Fehlerfälle
- NPC darf nicht in Wänden, Straßen oder Wasser stecken bleiben.
- Unerreichbares Ziel: kurze Wartezeit, alternative Route, danach sichere Idle-Position.
- Bei Bus-/Zugausfall darf kein NPC im Boarding-State hängen bleiben.
- NPCs dürfen bei Save/Load nicht doppelt gespawnt werden.
- Crowd-Dichte und Update-Rate über Qualitätsstufen skalieren.
- Tests bei Regen, Stoßzeit, Baustelle, Straßensperrung und Einsatzfahrzeug.

## 5. Empfohlene Implementierungsreihenfolge

1. Tutorial-Grundgerüst mit sechs Objectives, Journal und SaveGame-Checkpoint.
2. Ein NPC-Archetyp mit NavMesh, Tagesplan, Ampelreaktion und sicherem Fallback.
3. Kurzer Missionsstrang (Mission 1–4) mit einmaliger Belohnung und speicherbarem Fortschritt.
4. Wasser-Material für einen kleinen Mainufer-Testbereich, anschließend Regen-Ripples und Audiozonen.
5. Zwei weitere NPC-Archetypen und ÖPNV-Verhalten.
6. Hafen-Missionen und Story-Konsequenzen.
7. Erst danach Crowd-Skalierung und weitere Stadtteile.

## 6. Abnahmekriterien für einen spielbaren Vertical Slice

- Tutorial kann gestartet, pausiert, übersprungen und fortgesetzt werden.
- Mindestens vier Missionen lassen sich vollständig abschließen und nach Laden des Spielstands korrekt fortsetzen.
- Eine NPC-Person erreicht ein Tagesziel, reagiert auf Regen, wartet an einer Ampel und läuft nach einem Hindernis weiter.
- Wasser zeigt sichtbare Bewegung, glaubwürdige Reflexionen und Regenreaktion im Testbereich.
- Audio blendet beim Wechsel zwischen Ufer- und Hafenbereich sauber über.
- Bei einem 10-Minuten-Test entstehen keine dauerhaft festhängenden NPCs oder doppelten Missionsbelohnungen.
- Performance wird auf Zielhardware gemessen und dokumentiert; erst danach werden Qualitätsvoreinstellungen festgelegt.
