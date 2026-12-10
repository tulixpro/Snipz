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
