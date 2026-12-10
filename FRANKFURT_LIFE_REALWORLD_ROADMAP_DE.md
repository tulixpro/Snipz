# FRANKFURT LIFE — realistischer Stadtbau (Deutsch)

## Zielbild
Eine eigene, Frankfurt-inspirierte Stadt mit Mainufer, Skyline, Altstadt, Hafen/Logistik, Wohnvierteln, Gewerbe, Bahnnetz und Außenbezirken. Die Stadt soll wie eine zusammenhängende Spielwelt wirken, nicht wie eine Ansammlung einzelner Testwürfel.

## 1. Echte Asset-Basis

Das offizielle Epic-Projekt **City Sample** ist die erste technische und visuelle Asset-Referenz. Es enthält Stadtgebäude, Fahrzeuge und Menschenmengen und demonstriert unter anderem World Partition, Nanite, Lumen, Chaos, Mass AI, Niagara und MetaSounds. Die UE-5.8-Fassung enthält zusätzliche PCG-Stadtbau-Beispiele.

- [City Sample — Fab (kostenlos)](https://www.fab.com/listings/4898e707-7855-404b-af0e-a505ee690e68)
- [City Sample Vehicles — Fab (13 unterschiedliche Fahrzeuge)](https://www.fab.com/listings/2909157b-ddfa-4cef-a925-69dc2467021f)
- [City Sample Buildings — Fab (über 2.000 modulare Bauteile)](https://www.fab.com/listings/008fe959-5511-428e-93bd-f99b1179f6d5)
- [City Sample Crowds — Fab](https://www.fab.com/listings/903037e9-e1ac-4f41-96e8-1683c6fa7ad4)
- [UE-5.8-Update zu PCG und City Sample](https://www.unrealengine.com/learning/city-sample-gets-a-major-update-with-pcg-and-unreal-mcp-workflows)
- [Epic-Dokumentation zum City Sample](https://dev.epicgames.com/documentation/unreal-engine/city-sample-project-unreal-engine-demonstration?lang=en-US)

**Wichtig zum Asset-Status:** Diese Links sind eine geprüfte Startauswahl, aber die Pakete wurden noch nicht in dieses Projekt importiert. Die Fab-Seite muss im eigenen Epic-Konto geöffnet und das Paket der Bibliothek hinzugefügt werden. Anschließend separat in einem Testprojekt öffnen und über den Unreal Content Browser migrieren. Niemals Fab-Quelldateien in dieses öffentliche GitHub-Repository hochladen. Bei den extrahierten Einzelpaketen vorab die angegebene Engine-Kompatibilität prüfen; einige Einträge nennen ältere UE-Versionen. Die vollständige City-Sample-Fassung ist der bessere erste Kompatibilitätstest für UE 5.8.

## 2. Frankfurt-Spielwelt in Zonen planen
- Innenstadt: Skyline, Plätze, Geschäftsstraßen, Altstadt-inspirierte Gassen.
- Mainufer: Promenade, Uferstraßen, Brücken und Anlegestellen.
- Hafen: Wasserbecken, Kais, Lagerhallen, Kräne als Kulisse und Zufahrten.
- Bahn: Hauptbahnhof-inspirierter Knoten, S-Bahn-/Regionalbahn-Strecken, Haltepunkte und Wartungsbereich.
- Wohnen: Blockrandbebauung, Höfe, Parks, Schulen und kleine Läden.
- Gewerbe: Werkstätten, Lieferhöfe und Logistik.
- Stadtrand: Einfamilienhäuser, Felder, Waldstücke und Autobahnanschlüsse.

Straßengeometrie und Gebäude müssen auf ein gemeinsames Maßsystem, befahrbare Radien, Gehwege, Querungen und Streaming-Zellen abgestimmt werden.

## 3. Vertikaler Prototyp zuerst
Zuerst nur ein kleiner, hochwertiger und tatsächlich spielbarer Bezirk:
- ein begehbarer Laden mit Tür, Innenraum, Kasse und Interaktionspunkten;
- eine Kreuzung mit Fußgängerampel und Fahrzeugampel samt Zustandsautomat;
- ein kurzer Bahnabschnitt mit Bahnsteig und Zug-Testfahrt;
- ein Hafenabschnitt mit Wasser, Kai, Lagerhalle und befahrbarer Straße;
- ein Regen-Test mit Wetness-Material, Pfützen-Decals und Reflexionen;
- ein Bus mit Haltestelle, Fahrplan und einfacher Ticketbuchung in einer Ingame-App;
- ein kleiner NPC-Alltagstest mit Pendlern, Fahrgästen, Ladenpersonal und Fahrradfahrern.

Erst wenn dieser Ausschnitt in Unreal zuverlässig funktioniert, gespeichert und erneut geöffnet wurde, die Welt vergrößern.

## 4. Fahrzeuge: 100 unterschiedliche Modelle als langfristiges Ziel

Das Ziel ist **mindestens 100 klar unterscheidbare Fahrzeugmodelle**, nicht nur 100 gleichzeitig sichtbare Instanzen. Jedes Modell braucht eigene Silhouette und erkennbare Details; reine Farbvarianten zählen nicht als eigenes Modell.

Geplante Flotte:
- Pkw: Kleinwagen, Kompaktwagen, Limousinen, Kombis, Coupés, SUVs und sportliche Fahrzeuge;
- Antriebe: Elektro und Verbrenner;
- Nutzfahrzeuge: Lieferwagen, Transporter, leichte und schwere Lkw;
- öffentlicher Verkehr: mehrere Stadtbus-Typen und später Regionalbusse;
- Zweiräder: Fahrräder, E-Bikes, Motorräder und Motorroller;
- Sonderverkehr: kommunale Servicefahrzeuge und Einsatzfahrzeuge als zivile Stadtfahrzeuge.

**Beschaffungs- und Produktionsstrategie:**
1. Mit den 13 Fahrzeugen aus dem kostenlosen City Sample Vehicles Pack die technische Pipeline testen. Dieses Pack enthält Pkw-Kategorien, Lkw, Taxi, Bus und Lieferwagen; es erfüllt ausdrücklich noch nicht das 100-Modell-Ziel.
2. Danach weitere eigenständige, passend lizenzierte Modelle aus Fab oder selbst erstellte Modelle ergänzen. Vor jedem Import Lizenz, Unreal-Version, Rig, Materialqualität, Maßstab und Optimierungszustand prüfen.
3. Ein Fahrzeug-Inventar führen: Modellname, Kategorie, Quelle, Lizenz, Status, Skelett/Physik, LODs und Einbau-Test.
4. Keine echten Markenlogos oder geschützten Fahrzeugdesigns ungeprüft übernehmen. Für das Spiel bevorzugt eigenständige, glaubwürdige Fahrzeugdesigns.
5. Die 100 Modelle nicht alle gleichzeitig mit maximaler Detailstufe laden: LODs, Nanite wo sinnvoll, Streaming und Distanzsimulation einsetzen.

Die 100 Modelle sind ein langfristiges Asset-Ziel und noch nicht im Repository enthalten. Die tatsächliche Verkehrsdichte (fahrende und geparkte Fahrzeuge) wird separat auf der Zielhardware profiliert.

## 5. NPCs und glaubwürdiger Stadtalltag
- Unterschiedliche erwachsene Stadtbewohner mit variierter Kleidung, Frisuren, Rollen und Animationen statt identischer Klone.
- Nahbereich: detaillierte NPCs mit Gesprächen und Interaktionen.
- Mittel-/Fernbereich: vereinfachte Crowd-Varianten und LODs.
- Tagesabläufe: Pendler, Fahrgäste, Ladenpersonal, Lieferdienste, Bus-/Bahnpersonal, Radfahrer und Fußgänger.
- Fahrgäste können an Haltestellen warten, einsteigen, aussteigen oder einen Bus/Zug verpassen. Verpasste Anschlüsse lösen kleine Alltagsszenen aus, etwa Ärger, Umplanung oder Warten auf die nächste Verbindung.
- NPCs sollen auf Ampeln, Verkehr, Wetter, Verspätungen und Ereignisse reagieren.
- Crowd-Systeme und MetaHuman-Crowds sind vor großem Einsatz in UE 5.8.4 auf Stabilität und Performance zu testen.

## 6. Bahnhöfe, Busse und Ingame-Apps

### Bahnhöfe und Bahn
- Mehrere Bahnhöfe und kleinere Haltepunkte mit Bahnsteigen, Treppen/Aufzügen, Eingängen, Sitzgelegenheiten, Anzeigen, Uhren und Beleuchtung.
- Ein erster Streckenabschnitt mit Haltepunkten, Fahrplan und fahrplanbasierten Zugbewegungen.
- Später getrennte Linien für S-Bahn-/Regionalverkehr und Güterverkehr als Teil der Spielwelt.
- Fahrgäste laufen zu Bahnsteigen, warten, steigen ein und aus. Verspätungen und verpasste Anschlüsse können im Fahrgastverhalten sichtbar werden.
- Bahnhofsatmosphäre mit Hall, Schritten, Rollkoffern, Zugrollen, Bremsen, Türen, Warntönen und dynamischen Durchsagen. Audio nur selbst erstellen oder passend lizenzieren.

### Busnetz und Ticket-App
- Buslinien, Haltestellen, Fahrpläne, Ankunftsanzeigen und nachvollziehbare Routen.
- Eine fiktive Smartphone-App im Spiel: Linie und Ziel wählen, Tickettyp auswählen, Ticket mit Spielgeld kaufen und als digitales Ticket anzeigen.
- Tickets beim Einsteigen oder bei einer fiktiven Kontrolle prüfen; keine echten Zahlungsdaten oder realen Konten verwenden.
- NPCs kaufen Tickets, warten, steigen ein oder verpassen ihren Bus.

## 7. Geldsystem, Geschäfte, Parken und Gebäude
- Ingame-Konto mit Bargeld-/Kontostand, Einnahmen, Ausgaben und verständlichem Transaktionsverlauf.
- Legale Einnahmequellen über Jobs und Aufträge; Ausgaben für Tickets, Einkäufe, Reparaturen und Parkgebühren.
- Geschäfte mit begehbaren Innenräumen, Sortiment, Preisen, Kasse und Interaktionen. Zuerst wenige Innenräume hochwertig bauen, nicht jedes Gebäude sofort vollständig ausstatten.
- Parkplätze, Parkhäuser und Straßenparkplätze mit markierten Stellflächen, Parkdauer, Gebühren und belegten/freien Plätzen.
- Fahrzeuge können einparken und geparkt bleiben; Parkpositionen müssen gespeichert und beim Laden der Welt wiederhergestellt werden.
- Gebäude werden nach Priorität zugänglich: wichtige Geschäfte, Bahnhof, Werkstatt und ausgewählte Wohn-/öffentliche Gebäude zuerst. Andere Gebäude dürfen zunächst glaubwürdige, geschlossene Fassaden sein.

## 8. Zufallsereignisse und Rettungsdienste

Die Stadt kann kontrollierte, nicht-grafische Ereignisse erleben, die den Alltag verändern:
- liegengebliebene Fahrzeuge, kleinere Verkehrsstörungen, Straßensperrungen und Umleitungen;
- harmlose NPC-Konflikte oder fiktive Regelverstöße, auf die Ordnungskräfte reagieren;
- ein fiktives Überfall-/Diebstahl-Gameplay als abstrakte Mission mit klaren Spielregeln, Alarm-/Zeugen-System und Spielkonsequenzen — ohne reale Vorgehensanleitungen;
- Feuer als visuelles Ereignis an dafür vorgesehenen Spielobjekten, mit Rauch-/Flammeneffekten, Absperrung und Feuerwehrreaktion;
- medizinische Notfälle nur zurückhaltend und ohne grafische Darstellung; Rettungsdienst fährt zum Ereignis und NPCs erhalten Hilfe.

Polizei, Feuerwehr und Rettungsdienst brauchen getrennte Einsatzfahrzeuge, einfache Dispatch-Logik, Wegfindung, Blaulicht/Sirene als Audio-/Effektsystem und ein Ende des Einsatzes. Ereignisse müssen begrenzt, testbar und für Spieler nachvollziehbar sein; nicht alle Systeme gleichzeitig aktivieren.

## 9. Regen und Spiegelungen
Für nasse Straßen braucht es mehr als einen blauen Boden: Material-Parameter für Rauheit/Reflexion, Wetness-Masken, Pfützen-Decals, passende Beleuchtung und Lumen/Reflections-Einstellungen. Regenpartikel allein machen den Boden nicht nass. Qualität muss in Bewegung und bei verschiedenen Tageszeiten geprüft werden.

## 10. Ampeln und Stoppschilder
Ampeln brauchen einen eindeutigen Zustandsautomaten (Rot → Rot/Gelb → Grün → Gelb → Rot), Kreuzungszuordnung und Fußgängerphasen. Stoppschilder brauchen Haltelinie und Vorfahrtslogik. Das ist Gameplay-/Verkehrslogik, kein bloßes Deko-Modell.

## 11. Prüfung und Performance
1. Projekt in UE 5.8.4 öffnen.
2. Output Log auf Python-, Asset- und Blueprint-Fehler prüfen.
3. Level speichern, schließen und erneut öffnen.
4. Play-in-Editor testen: Kollision, Beleuchtung, Streaming, Interaktionen und Speicherstände.
5. Statistiken/Profiler prüfen und auf der Zielhardware messen.
6. Screenshots von Übersicht, Straßenniveau, Bahnhof, Hafen und Innenraum dokumentieren.
7. Fahrzeug- und NPC-Zahlen stufenweise erhöhen; erst nach Messung freigeben.

Ein grüner Editor-Viewport allein ist kein vollständiger Test. Dieses Repository kann den Unreal Editor nicht fernsteuern; die Tests müssen auf dem PC des Entwicklers ausgeführt werden. Die 100 Fahrzeugmodelle, die vollständig begehbare Stadt und die Ereignissimulation sind Entwicklungsziele, keine bereits implementierten Funktionen.


## 12. Größere Fahrzeug-Auswahl und zusätzliche Asset-Kandidaten

Die 13 City-Sample-Fahrzeuge sind nur die erste realistische Fahrphysik-Referenz. Weitere Fab-Kandidaten zur Prüfung:

- [Vehicle Variety Pack — 5 kostenlose, fahrbare Fahrzeuge mit Innenräumen](https://www.fab.com/listings/dc1ada50-2523-44b1-b0e2-a72d14076fb4): Sportwagen, Hatchback, Pickup, SUV und Kasten-Lkw.
- [Vehicle Variety Pack Volume 2 — 4 kostenlose, fahrbare Fahrzeuge mit Innenräumen](https://www.fab.com/listings/591e3b3f-9d49-4cd2-8e28-d471c1a10cab): Limousine, Liefer-Lkw, SUV und Campervan.
- [Everyday Vehicles Pack — 35 Assets](https://www.fab.com/listings/b74407df-f96b-4d09-a725-2e6d00ccbf97): laut Beschreibung 27 Fahrzeugmodelle plus 8 Straßen-/Garagenobjekte, darunter Pkw, Lieferfahrzeuge, Busse, Feuerwehr und Rettungswagen. Preis und Lizenz vor dem Kauf prüfen.
- [Lowpoly City Vehicles — 84 stilisierte Fahrzeuge](https://www.fab.com/listings/755bc32f-870b-425e-b3f5-8fbe40ee79f3): sehr breite Auswahl von Fahrrädern und Pkw bis Bus, Tram, Metro, Schiff und Flugzeug. **Nicht fotorealistisch**, ohne LODs und ohne Animation/Rigging laut Listing; daher höchstens für entfernte Hintergrundfahrzeuge oder als Platzhalter verwenden, nicht als Kern der realistischen Nahbereichsflotte.

Diese Pakete dürfen nicht einfach addiert und als 100 fertige, einzigartige, realistische Autos gezählt werden: Kategorien überschneiden sich, manche Assets sind stilisiert, einige sind nur statische Meshes und die Lizenz-/Engine-Kompatibilität muss geprüft werden. Ziel bleibt eine kuratierte Bibliothek mit mindestens 100 eigenständigen, glaubwürdigen Fahrzeugmodellen. Vor Import jedes Modell in einer Asset-Tabelle erfassen und Dubletten aussortieren.

### Fahrzeugklassen für die vollständige Bibliothek
- 35–45 Pkw-Modelle: Kleinstwagen, Kleinwagen, Kompaktklasse, Limousinen, Kombis, Coupés, Cabrios, SUVs und sportliche Fahrzeuge.
- 10–15 Nutzfahrzeuge: Lieferwagen, Kastenwagen, Pick-ups, Abschleppwagen und Kleintransporter.
- 10–15 schwere Fahrzeuge: verschiedene Lkw, Sattelzugmaschinen, Anhänger, Müllfahrzeuge und Baustellenfahrzeuge.
- 8–12 Busse: Stadtbusse, Gelenkbusse, Elektrobusse, Überlandbusse und Reisebusse.
- 8–12 Zweiräder: Fahrräder, E-Bikes, Motorroller und Motorräder.
- 10–15 öffentliche und kommunale Fahrzeuge: Taxi, Polizei-, Feuerwehr-, Rettungs-, Straßenreinigungs- und Servicefahrzeuge.
- Zusätzlich separate Schienenfahrzeuge: S-Bahn, Regionalzug, Tram und Güterzug.

Die Zahlen sind Beschaffungsziele und keine bereits vorhandenen Assets. Für den realistischen Stil müssen Nahbereichsfahrzeuge hochwertige Materialien, Innenräume, korrekte Räder, Beleuchtung, LODs und passende Fahrphysik besitzen. Vereinfachte/stilisierte Modelle dürfen nicht unbemerkt mit den fotorealistischen Kernfahrzeugen vermischt werden.

## 13. Fahrzeug-Interaktionen und fiktive Diebstahl-Szenen

Fahrzeuge erhalten ein Interaktionssystem mit verschlossenen/unverschlossenen Zuständen, Besitzstatus, Alarmzustand und NPC-Reaktionen. Für eine fiktive Mission kann eine kurze, nicht-anleitende Animation abgespielt werden: Spieler startet eine abstrakte Interaktion, Kamera zeigt eine kurze inszenierte Szene, danach wechselt das Spiel in den Fahrmodus oder bricht die Aktion bei einer Reaktion ab. Keine realistischen Anleitungen, Werkzeuge, Schließsystem-Umgehung oder technische Schritte zum unerlaubten Öffnen/Starten eines echten Autos darstellen.

Mögliche Spielreaktionen:
- Fahrzeughupe oder Alarm als abstrakter Spieleffekt;
- Besitzer/NPC bemerkt die Situation, ruft Hilfe oder entfernt sich;
- Passanten schauen hin, halten Abstand oder verständigen die Polizei;
- Polizei erhält einen fiktiven Einsatzhinweis und fährt zum markierten Ereignis;
- Fahndungs-/Konsequenzsystem mit verständlichem Spielstatus, Abklingzeit und Auswirkungen auf Missionen;
- Fahrzeugbesitz, Rückgabe, Abschleppen und Parkpositionen werden im Spielstand gespeichert.

Die Animation soll filmisch und spielmechanisch funktionieren, nicht reale Vorgehensweisen nachbilden.

## 14. NPC-Reaktionen als Zustands- und Ereignissystem

NPCs erhalten kontextabhängige Reaktionszustände, beispielsweise Alltag, aufmerksam, überrascht, besorgt, ausweichend, Hilfe holen und beruhigt. Auslöser können laute Geräusche, ein Verkehrsunfall, ein Feuer, ein Einsatzfahrzeug, eine Verspätung oder ein sichtbarer Regelverstoß sein.

- Reaktionen unterscheiden sich nach Rolle und Situation: Fahrgäste, Ladenpersonal, Anwohner, Radfahrer und Verkehrsteilnehmer.
- NPCs können stehen bleiben, Abstand nehmen, andere warnen, einen sicheren Ort aufsuchen oder Hilfe rufen.
- Rettungs- und Einsatzkräfte bekommen eigene Wegfindung, Ankunft, Absicherung und Abschlussanimationen.
- Reaktionen müssen priorisiert und begrenzt werden, damit nicht die ganze Stadt gleichzeitig dieselbe Animation startet.
- Keine grafischen Verletzungsdarstellungen; Notfälle werden zurückhaltend und nicht explizit inszeniert.

## 15. Ausrüstung und Konflikte — sichere Spielgestaltung

Keine Waffen-Kauf-, Waffeninventar- oder Waffenhandhabungsfunktion für dieses Projekt einplanen. Spannung und Konflikte können stattdessen über Dialoge, Verfolgungs-/Fluchtmissionen ohne Waffen, Alarmanlagen, Absperrungen, Beweissuche, Verhandlungen und Rettungsaufgaben entstehen. So bleiben die Ereignisse spielbar, ohne Waffen oder deren Einsatz nachzubilden.



## 16. Automatischer Projektstart und Story-Prototyp

Das Projekt erhält eine dedizierte Startkarte unter `/Game/Maps/FL_Main`. Ein kleines Python-Bootstrap-Skript erzeugt sie beim ersten Editorstart und lädt sie bei späteren Starts, ohne sie erneut zu überschreiben. Die Road-Geometrie des Greybox-Generators wurde korrigiert; ein PlayerStart ist vorgesehen. Das bleibt eine grobe Blockout-Karte.

Die Story-/Handy-Konzeption ist in `FRANKFURT_LIFE_STORY_AND_PHONE.md` dokumentiert. Das Bug-/Testprotokoll steht in `FRANKFURT_LIFE_BUG_TESTPLAN.md`. Missionen und Smartphone-Apps sind Designspezifikationen, noch keine fertigen Gameplay-Blueprints.


## 17. Erweiterte Starter-Stadt und strukturierte Gameplay-Daten

Der Greybox-Generator ergänzt jetzt einen Hauptbahnhof-Blockout mit sechs Bahnsteigen, einen Busbahnhof mit zehn Bussteigen, Einzelhandels-Gebäudeschalen, Parkhäuser, Parkbuchten, Fahrradspur-Markierungen und Stadtteil-Marker (Innenstadt, Bankenviertel, Hauptbahnhof, Sachsenhausen, Osthafen, Messe). Das sind einfache Primitive, keine fertigen Modelle oder funktionierenden Verkehrsnetze.

`Content/Data/FrankfurtLife_GameplayConfig.json` enthält strukturierte Prototyp-Daten: Spielwährung und Transaktionsarten, Smartphone-App-Aufteilung, ÖPNV-Zustände, NPC-Rollen, fiktive Stadtereignisse, 15 Missions-IDs und Fahrzeug-Kategorien mit dem Ziel von 100 unterschiedlichen Modellen. Die JSON-Datei ist noch nicht mit einem Runtime-System verbunden.

Nächste echte Implementierungsschritte: JSON als Unreal Data Asset/Data Table verfügbar machen, UI-Widgets für Smartphone/Ticketkauf, SaveGame für Geld/Missionen, NPC- und Transit-Blueprints, anschließend Play-in-Editor- und Performance-Tests. Der Generator erzeugt weiterhin nur eine editierbare Greybox.


## 18. Himmel, Tageszeit und Wetter — Realismus-Ziel

- Einen echten zeitgesteuerten Tageszyklus aufbauen: Morgendämmerung, Sonnenaufgang, Vormittag, Mittag, Golden Hour, Sonnenuntergang, blaue Stunde und Nacht.
- Directional Light als Sonne mit zeitabhängigem Winkel, Intensität und Farbtemperatur; Sky Atmosphere und Sky Light dynamisch aktualisieren.
- Mond und Sternenhimmel nachts einblenden; Sterne müssen bei Dämmerung und hellem Himmel weich ausblenden. Wolken bewegen sich abhängig von Wind und Wetter.
- Volumetric Clouds, volumetrischer Nebel, Lumen und Virtual Shadow Maps nur mit skalierbaren Qualitätsstufen einsetzen. Nicht jede Option muss auf jeder Hardware maximal laufen.
- Wetterzustände: klar, leicht bewölkt, bedeckt, leichter/starker Regen und Nebel. Übergänge graduell statt harter Sprünge.
- Nasse Straßen benötigen Wetness-Parameter, Pfützen-Decals und abgestimmte Reflexionen. Regenpartikel allein reichen nicht.
- Straßenlaternen, Schaufenster und Fahrzeuglichter reagieren auf Uhrzeit und Helligkeit. Innenräume dürfen beim Wechsel nicht plötzlich falsch belichtet sein.
- Testmatrix: Mittag, Sonnenuntergang, Nacht, Regen bei Nacht, Nebel am Morgen und Übergänge dazwischen.

## 19. Smartphone-Ausbau und Personalisierung

Zusätzliche Apps: Autohaus, Personalisieren und Stadtmeldung. Die Karte erhält Filter für Geschäfte, Autohäuser, Parkplätze, ÖPNV und Einsatzmeldungen. Personalisierung umfasst Hintergrundbilder (Skyline, Mainufer, Hafen, Sonnenuntergang/Nacht), Hüllenfarben, App-Symbole, Rastergröße, Sperrbildschirm-Uhr und Benachrichtigungston. Vorschau vor Übernahme und Speicherung pro Spielstand.

Alle Smartphone-Apps brauchen einen gemeinsamen Navigationsrahmen, einheitliche Zurück-/Schließen-Funktion, Controller-Unterstützung, skalierbare UI und klare Benachrichtigungsprioritäten. Keine echten Konten oder Zahlungen.

## 20. Autohäuser und Fahrzeugbesitz

- Fiktive Autohäuser und Gebrauchtwagenzentrum als Kartenorte.
- Fahrzeugkatalog mit mindestens 100 eigenständigen Modellen als langfristiges Ziel; Kategorien und technische Spieldaten anzeigen.
- Kaufablauf: Bestand/Preis anzeigen, Spielgeld prüfen, Kauf bestätigen, Geld genau einmal abbuchen, Fahrzeugbesitz eintragen, Garage aktualisieren und Transaktion protokollieren.
- Fahrzeug-App zeigt Sammlung, aktives Fahrzeug, Zustand, Parkposition und Wartung.
- Fehlerfälle ausdrücklich testen: zu wenig Geld, doppelter Klick, fehlender Lagerbestand, SaveGame-Unterbrechung und erneutes Laden.

## 21. Rettungsdienst und Einsatzlogik

Polizei, Feuerwehr und Rettungsdienst werden als getrennte Einsatzfraktionen mit eigenen Fahrzeugen und Zustandsautomaten geplant: Meldung → Warteschlange → Einheit zuweisen → Anfahrt → Einsatzort → Absicherung/Hilfe → Abschluss → Rückkehr. Verkehr kann auf Blaulicht/Sirene reagieren und Kreuzungen freigeben. Rettungsdienst-Szenen bleiben nicht-grafisch.

Ereignisse wie medizinischer Notfall, kleiner Brand und Verkehrsstörung müssen eine begrenzte Anzahl aktiver Einsätze haben, Cooldowns besitzen und in reproduzierbaren Testfällen ablaufen. Einsatzfahrzeuge dürfen nicht spawnen, wenn Straßen blockiert sind, ohne einen sicheren Alternativpfad zu prüfen.

## 22. Implementierungsstatus und Reihenfolge

Alle obigen Punkte sind Entwicklungsziele. Die Gameplay-JSON ist nur Datenentwurf und wird nicht automatisch als Unreal-System ausgeführt. Priorität: (1) Himmel/Tageszyklus, (2) Smartphone-Rahmen und Personalisierung, (3) Spielgeld + Autokauf mit wenigen Testfahrzeugen, (4) Wetter/Nässe, (5) ein vollständiger Rettungsdienst-Testfall. Erst danach Inhalte und Fahrzeugzahl erhöhen. Jede Funktion benötigt PIE-Test, Save/Load-Test und Performance-Profiling in UE 5.8.4.


## 23. Mikromobilität: Fahrräder, E-Bikes und E-Scooter

Zusätzlich zur Pkw-Flotte kommen City-/Trekkingräder, Rennräder, Mountainbikes, BMX, Falträder, Lastenräder, E-Bikes, E-Lastenräder und E-Scooter. Die 100 unterschiedlichen Pkw-Modelle bleiben ein separates Ziel; Fahrräder und Roller zählen nicht dazu.

- Eigene Fahrradwege, Fahrradständer, Roller-Abstellflächen, Verleihstationen, Ladepunkte und Reparaturständer.
- Persönliche Fahrräder/Roller können in Garage bzw. Inventar gespeichert werden. Leih-E-Scooter erhalten fiktive Abhol-/Rückgabe-Interaktionen und Spielgeld-Abrechnung.
- Fahrbare Modelle benötigen eigene Pawn-/Vehicle-Blueprints, Lenkung, Radrotation, Physik, Kamera, Audio, Beleuchtung und SaveGame-Integration. Ein Static Mesh oder ein Anbieter-Blueprint ist nicht automatisch ein getestetes Fahrzeugsystem.
- NPC-Radfahrer benötigen Spurführung, Kreuzungs-/Fußgängerlogik und LOD-/Distanzverhalten.
- Asset-Kandidaten, Lizenzhinweise und Import-Checkliste stehen in FRANKFURT_LIFE_ASSET_MANIFEST_DE.md. Kein externes Mesh ist damit bereits importiert.


## 13. Zusätzlicher Stadt-Blockout-Pass (Dezember 2026)

Der Editor-Generator wurde um eine erste Detailrunde erweitert:
- durchgehende Gehweg-Streifen entlang der Hauptachsen;
- vereinfachte Zebrastreifen an zentralen Kreuzungen;
- Straßenlaternen-Platzhalter in der Innenstadt und am Ufer;
- Baum-Silhouetten im Park und an der Promenade;
- wenige statische Fahrzeug-Silhouetten als Maßstabsreferenz.

**Einordnung:** Das sind weiterhin einfache Würfel-Platzhalter aus dem Unreal-Cube-Mesh. Sie machen die Blockout-Struktur lesbarer, sind aber weder fotorealistische Assets noch funktionierende Ampeln, animierter Verkehr oder fahrbare Autos. Der Generator entfernt beim Neuaufbau alle vom Generator markierten `FL_Map_`- und alten `FL_Blockout_`-Actors im aktuell geöffneten Level. Deshalb vor dem Ausführen eine Kopie des Levels sichern und ausschließlich `FL_Main` verwenden.

## 14. Realismus-Prioritäten für den nächsten Art- und Gameplay-Pass

1. **Stadt-Silhouette:** echte modulare Fassaden, unterschiedliche Dachlinien, Balkone, Fenster, Schaufenster und Landmarken statt gleichförmiger Würfel.
2. **Straßenraum:** Bordsteine, Rinnen, Markierungen, Verkehrszeichen, Ampel-Blueprints, Haltestellen und Einfahrten.
3. **Materialien:** Asphalt mit variierter Rauheit, Pflaster, Beton, Glas, Metall, Fassadenmaterialien, Decals und bei Regen kontrollierte Wetness.
4. **Fahrzeuge:** erst ein hochwertiges, lizenziertes Testauto mit Innenraum, Rädern, Licht, Physik und Schadenszonen vollständig integrieren; danach Varianten und weitere Fahrzeugklassen.
5. **Verkehr:** Fahrspuren, Kreuzungslogik, Ampelphasen, Parkzustände und vereinfachte Fernverkehrssimulation.
6. **Performance:** World Partition/Streaming, HLODs, Instancing für wiederholte Props, LODs, Nanite wo sinnvoll und Profiling auf Zielhardware.

Die statischen Verkehrssilhouetten im Blockout zählen nicht als echte Fahrzeugmodelle und sind nicht fahrbar. Für das Ziel von 100 unterschiedlichen Fahrzeugmodellen muss ein Asset-Inventar mit Modell, Quelle, Lizenz, Importstatus, Rig/Physik, LODs und Teststatus geführt werden.
