# FRANKFURT LIFE — Story, Smartphone und Personalisierung

**Status:** Designkonzept für den Prototyp. Die beschriebenen Funktionen sind noch nicht als fertige Runtime-Systeme implementiert oder in Unreal getestet.

## Grundidee
Der Spieler kommt in eine Frankfurt-inspirierte Stadt, beginnt mit wenig Geld und baut sich ein eigenes Leben auf. Die Geschichte verbindet Alltag, Freundschaften, Arbeit, Mobilität, Fahrzeuge und Entscheidungen über die Zukunft eines alten Hafen- und Bahnviertels.

## Hauptfiguren
- **Mika:** neue Person in der Stadt, Spielerfigur; Name und Aussehen später anpassbar.
- **Leyla:** kennt den Nahverkehr und hilft beim Einstieg.
- **Jonas:** arbeitet in einer Werkstatt und vermittelt erste legale Jobs.
- **Samira:** organisiert ein Nachbarschaftsprojekt im Hafenviertel.
- **Herr Yilmaz:** Kioskbetreiber und Kontaktpunkt für lokale Geschichten.

## Kapitel 1 — Ankommen
1. Ein neuer Morgen — Start am Bahnhof und Karten-Einführung.
2. Das richtige Ticket — Busfahrt planen und digitales Ticket mit Spielgeld kaufen.
3. Zu spät — einem NPC nach einem verpassten Bus helfen.
4. Der erste Arbeitstag — legalen Aushilfsjob beginnen.

## Kapitel 2 — Das Viertel
5. Kleine Wege — Pakete zwischen Kiosk, Werkstatt und Hafen liefern.
6. Parkplatz gesucht — freien Parkplatz finden und bezahlen.
7. Offene Türen — Laden betreten und einkaufen.
8. Nachbarschaftsabend — Stadtteilfest vorbereiten.

## Kapitel 3 — Veränderungen am Hafen
9. Neue Pläne — Hinweise zur Zukunft des Hafenviertels sammeln.
10. Der verpasste Anschluss — Zugverspätung verändert den Tagesplan.
11. Stromausfall — Bereiche absichern und Einsatzkräfte lotsen.
12. Eine Entscheidung — zwischen zwei legalen Zukunftsplänen wählen.

## Kapitel 4 — Eine Stadt für alle
13. Der große Tag — Stadtteil-Event organisieren.
14. Letzte Verbindung — Fahrgäste sicher zu Haltestellen bringen.
15. Frankfurt lebt — Abschluss mit Konsequenzen aus den Entscheidungen.

## Smartphone — Funktionsumfang

### Apps
1. **Karte:** Spielerposition, Missionen, Läden, Autohaus, Parkplätze, Haltestellen, Bahnhöfe, Einsatz- und Straßensperrungsmarker; Filter und Routenplanung.
2. **ÖPNV:** Linien, Abfahrten, Umstiege, Verspätungen und Alternativen.
3. **Tickets:** fiktive Tickettypen, Kauf mit Spielgeld, digitales Ticket und Gültigkeit.
4. **Bank:** Kontostand, Einnahmen, Ausgaben und Transaktionsverlauf.
5. **Jobs:** legale Tätigkeiten, Schichten, Aufgaben und Bezahlung.
6. **Nachrichten:** Story-Dialoge, NPC-Nachrichten und Missionshinweise.
7. **Fahrzeug:** eigene Fahrzeuge, Zustand, Parkposition, Wartung und aktives Fahrzeug.
8. **Autohaus:** Fahrzeugkatalog nach Klassen, technische Spieldaten, Preis, Kaufbestätigung und Übergabe in die eigene Garage.
9. **Personalisieren:** Hintergrundbild, Handyhüllenfarbe, Sperrbildschirm-Uhr, Benachrichtigungston, App-Layout und App-Symbole.
10. **Stadtmeldung:** Verkehrsstörungen, Straßensperrungen sowie Statusmeldungen von Feuerwehr und Rettungsdienst.
11. **Einstellungen:** Audio, Untertitel, Grafik, Steuerung und Barrierefreiheit.

### Handy-Personalisierung
- Hintergrundbilder: Skyline bei Sonnenuntergang, Nacht-Skyline, Mainufer, Hafen und Standardmotiv.
- Gehäuse-/Hüllenfarben und mehrere App-Symbolstile.
- Kompaktes oder großes App-Raster.
- Unterschiedliche Sperrbildschirm-Uhren und Benachrichtigungstöne.
- Vorschau vor dem Übernehmen; Einstellungen pro Spielstand speichern.
- Zusätzliche kosmetische Designs können über Missionen oder Spielgeld freigeschaltet werden.

### Fahrzeugkauf
- Fiktive Autohäuser und Gebrauchtwagenzentrum auf der Karte.
- Katalog mit mindestens 100 unterschiedlichen Modellen als langfristiges Ziel, gruppiert nach Fahrzeugklasse.
- Kauf ausschließlich mit Spielgeld: Kontostand prüfen, Kauf bestätigen, Betrag abbuchen, Fahrzeug in Garage/Inventar eintragen und Bankhistorie aktualisieren.
- Fahrzeug-App zeigt Besitz, Zustand, Standort und aktives Fahrzeug.
- Keine echten Zahlungen oder realen Kontodaten.

## Himmel, Tageszeit und Wetter
- Zeitgesteuerter Tagesablauf mit Morgendämmerung, Sonnenaufgang, Mittag, Golden Hour, Sonnenuntergang und Nacht.
- Sonne bewegt sich passend zur Spielzeit; Himmelshelligkeit und Farbtemperatur ändern sich kontinuierlich.
- Mond und Sterne werden nachts sichtbar und verblassen mit zunehmender Dämmerung.
- Wolkenbewegung, Nebel, Bewölkung und Regen mit sanften Übergängen.
- Straßen werden bei Regen über Material-Wetness und Pfützen sichtbar nass; Beleuchtung und Reflexionen müssen bei Tag und Nacht geprüft werden.
- Straßenlaternen und Fahrzeugbeleuchtung schalten abhängig von Lichtverhältnissen.
- Zieltechnik: Sky Atmosphere, Directional Light, Volumetric Clouds (mit Performance-Option), Lumen und skalierbare Schatten. Einstellungen müssen auf Zielhardware profiliert werden.

## Rettungsdienst und andere Einsatzkräfte
Polizei, Feuerwehr und Rettungsdienst bekommen getrennte Einsatzfahrzeuge und einen nachvollziehbaren Ablauf: Meldung, Zuweisung, Anfahrt, Eintreffen, Absicherung, Hilfe und Rückkehr. Verkehrsteilnehmer sollen Einsatzfahrzeugen Platz machen. Rettungsdienst-Szenen bleiben nicht-grafisch; NPCs erhalten Hilfe, ohne explizite Verletzungsdarstellungen.

Mögliche Ereignisse: kleinere Verkehrsstörung, medizinischer Notfall, fiktiver Gebäudebrand und ÖPNV-Ausfall. Ereignisse müssen begrenzt, reproduzierbar testbar und nach einer Abklingzeit erneut auslösbar sein.

## Produktionsreihenfolge
1. Startmenü, Spielerbewegung und eine kleine spielbare Zone.
2. Tag-Nacht-Zyklus mit Sonne, Mond, Sternen und automatischem Stadtlicht.
3. Smartphone-Grundmenü mit Karte, Benachrichtigungen und Personalisierung.
4. Geldsystem, Garage und ein funktionierender Fahrzeugkauf mit wenigen Testfahrzeugen.
5. Wetter mit Regen und nassen Straßen.
6. Eine getestete Rettungsdienst-Situation mit Dispatch, Anfahrt und Abschluss.
7. Danach weitere Apps, Fahrzeugmodelle, NPC-Tagesabläufe und Missionen.

## Daten- und Speichermodell
Jede Mission, App, Fahrzeugdefinition und Wetterkonfiguration sollte über Data Assets/Data Tables oder klar versionierte Datenstrukturen eingebunden werden. Spielgeld, Besitz, aktive Fahrzeuge, Handy-Design und Fortschritt gehören in ein SaveGame-System. Kauftransaktionen müssen atomar sein: erst Guthaben prüfen, dann genau einmal abbuchen und Besitz eintragen; bei Fehlern darf kein Geld verloren gehen.

## Qualitätssicherung
- Zeitübergänge und Wetterwechsel an festen Testzeiten prüfen.
- Tag/Nacht mit Innenräumen, Fahrzeuglichtern, Schatten und Reflexionen testen.
- Smartphone auf Tastatur/Maus und Controller prüfen; jede App muss sauber schließen und öffnen.
- Fahrzeugkauf mit zu wenig Geld, ausreichendem Geld und schnellem Doppelklick testen.
- Rettungsdienst bei blockierter Straße, mehreren Ereignissen und leerer Einsatzfahrzeug-Flotte testen.
- Spielstand speichern, schließen, erneut öffnen und alle Zustände vergleichen.
- Erst nach Tests in Unreal als implementiert markieren.

## Fahrräder und E-Scooter

Die Stadt erhält Fahrräder, E-Bikes, Lastenräder und E-Scooter. Geplant sind Fahrradwege, Abstellbügel, Leihroller-Stationen, Ladepunkte und Reparaturständer. Eigene Fahrzeuge werden in der Fahrzeug-App angezeigt; Leihroller können an markierten Stationen fiktiv ausgeliehen und zurückgegeben werden. Ein Akku-Status ist für elektrische Modelle vorgesehen. Die Fahrbarkeit muss mit eigenen Unreal-Pawns/Blueprints umgesetzt und getestet werden; reine 3D-Modelle sind zunächst nur Kulisse.

Die 100 unterschiedlichen Pkw-Modelle bleiben ein separates Ziel. Fahrräder und E-Scooter werden zusätzlich gezählt.

Eine recherchierte Importliste mit Asset-Kandidaten und Lizenz-/Qualitätsprüfung steht in FRANKFURT_LIFE_ASSET_MANIFEST_DE.md.
