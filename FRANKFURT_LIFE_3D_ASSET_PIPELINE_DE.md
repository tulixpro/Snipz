# FRANKFURT LIFE — 3D-Assetbasis und Beschaffungsplan

**Ziel:** Ein eigenständiges, fotorealistisches Windows-Spiel mit integrierter Unreal-Laufzeit. Der Spieler soll weder Browser noch Unreal Editor installieren müssen.

**Ehrlicher Status:** Diese Datei dokumentiert geprüfte Bezugsquellen und den Integrationsplan. In diesem Commit wurden keine Marketplace-Dateien heruntergeladen oder ins Projekt importiert. Für Fab-Downloads ist ein berechtigtes Epic/Fab-Konto und der vorgesehene Download-/Exportweg erforderlich. Modelle gelten erst nach Import, Lizenzprüfung und In-Game-Test als integriert.

## 1. Erste Basis: Epic City Sample

- [Offizielle City-Sample-Projektseite](https://www.unrealengine.com/en-US/blog/city-sample)
- [City Sample auf Fab](https://www.fab.com/listings/4898e707-7855-404b-af0e-a505ee690e68)
- [Epic-Dokumentation zum City Sample](https://dev.epicgames.com/documentation/en-us/unreal-engine/city-sample-project-unreal-engine-demonstration)
- [Fab-Lizenzbedingungen](https://www.fab.com/eula?lang=en)

Warum diese Quelle zuerst geprüft wird:
- Epic beschreibt das Sample als vollständige Stadt-Demonstration mit Gebäuden, Fahrzeugen und Crowd-/MetaHuman-Figuren.
- Es zeigt Technologien für große Stadtwelten, Beleuchtung, Verkehr und Menschenmengen.
- Die Assets dürfen nicht einfach als lose Dateien weiterverteilt werden. Die Lizenz muss für jedes verwendete Produkt geprüft werden; eingebundene Inhalte dürfen nur im zulässigen Projekt-/Objektcode-Kontext weitergegeben werden.

**Wichtig:** Das City Sample ist eine technische und visuelle Basis, nicht Frankfurt und nicht unser fertiges Spiel. Es muss in einer separaten Kopie geöffnet und geprüft werden. Danach werden nur geeignete, lizenzierte Inhalte gezielt in Frankfurt Life migriert. Keine ungeprüfte Komplettkopie.

## 2. Benötigte Asset-Gruppen

| Gruppe | Erste echte Inhalte | Qualitätsanforderungen |
|---|---|---|
| Stadtarchitektur | Wohn- und Bürohäuser, Altbau-Fassaden, moderne Hochhäuser, Bahnhof, Ladenfronten | PBR-Materialien, korrekte Maßstäbe, Innenräume dort, wo betretbar |
| Straßenraum | Bordsteine, Ampeln, Schilder, Haltestellen, Laternen, Parkautomaten | modulare Varianten, Kollision, Nachtbeleuchtung |
| Fahrzeuge | Pkw, Lieferwagen, Busse, Taxis, Einsatzfahrzeuge als zivile Kulisse | Innen-/Außenmodell, Räder/Rig, LODs, rechtmäßige Marken-/Designnutzung |
| Schiene | Straßenbahn, S-Bahn, Regionalzug, Bahnsteig- und Gleisobjekte | maßstäbliche Wagen, Türen, Innenraum, Animation |
| Menschen | unterschiedliche Erwachsene und Jugendliche nur altersgerecht dargestellt, Kleidung und Körperformen vielfältig | geriggte Skelette, Gesichtsanimationen, LODs, natürliche Lauf-/Sitz-/Arbeitsanimationen |
| Innenräume | Kiosk, Supermarkt, Café, Wohnung, Bahnhofshalle | modular, begehbar, Kollision, Beleuchtung |
| Natur/Wasser | Mainufer, Hafenbecken, Bäume, Gras, Wasseroberfläche | passende Materialien, Wind-/Wasseranimation, Performance |

## 3. NPC-Qualität: nicht nur Standmodelle

Jeder NPC benötigt mehr als ein hübsches Mesh:
- passendes Rig/Skelett und Retargeting auf ein gemeinsames Animationssystem;
- Idle, Gehen, Laufen, Sitzen, Warten, Telefonieren und einfache Arbeitsabläufe;
- Navigation mit Kollisionsvermeidung und klaren Gehbereichen;
- Tagesabläufe und einfache Zustände wie unterwegs, einkaufen, arbeiten und nach Hause gehen;
- situationsgerechte Reaktionen und Dialogzeilen ohne aufdringliche Wiederholungen;
- begrenzte Simulationsdistanz und LOD-/Animationsbudget für stabile Bildrate.

Für die erste spielbare Version werden wenige gut ausgearbeitete NPC-Typen eingesetzt. Erst danach wird die Menge erhöht.

## 4. Fahrzeuge: Modell ist nicht gleich fahrbares Auto

Ein importiertes Fahrzeugmodell allein kann nicht gefahren werden. Zusätzlich braucht jedes Fahrzeug:
- geeignetes Rig/Skeletal Mesh oder sauber getrennte Rad-/Lenkkomponenten;
- Fahrzeug-Physik, Lenkung, Bremsen, Rückwärtsgang und Kamera;
- Innenraumkamera und Cockpit-Interaktion;
- Sound, Licht, Spiegel und Kollision;
- LODs und Tests bei verschiedenen Geschwindigkeiten.

Zuerst werden wenige Fahrzeugklassen vollständig spielbar gemacht. Eine große Zahl dekorativer, aber nicht fahrbarer Autos ist kein Ersatz.

## 5. Frankfurt statt generischer Fantasiestadt

Die Welt wird abschnittsweise nach realen Stadtmerkmalen aufgebaut:
1. Hauptbahnhof und Vorplatz;
2. Innenstadt mit Einkaufsstraßen und Seitenstraßen;
3. Mainufer und Brücken;
4. Hafen-/Osthafenbereich;
5. Skyline-/Bankenviertel.

Reale Orte werden als eigene Nachbildung gestaltet. Fremde Spielkarten oder fremde Marken-/Gebäudemodelle werden nicht als Frankfurt ausgegeben. Für markante Gebäude werden Referenzfotos und selbst erstellte oder korrekt lizenzierte Modelle verwendet.

## 6. Import-Gate für jedes Asset

Kein Modell kommt direkt ungeprüft in den Haupt-Branch. Für jedes Asset werden festgehalten:
- Produktname, Urheber, exakte Quell-URL und Abrufdatum;
- Lizenztyp und Nachweis der Nutzungs-/Weitergaberechte;
- Dateiformat und erlaubte Engine-Version;
- Texturen, Materialslots, Maßstab, Pivot und Achsen;
- Rig/Animation, Kollision, LODs und Nanite-Eignung;
- Importtest in UE 5.8.4 und Screenshot/Ergebnis im Testlevel.

Assets aus Fab dürfen nicht als lose Quelldateien in ein öffentliches GitHub-Repository hochgeladen werden, wenn die Lizenz dies nicht erlaubt. Das Repository enthält nur eigene Projektdateien und Verweise/Metadaten, keine unzulässig weitergegebenen Marketplace-Inhalte.

## 7. Reihenfolge der Umsetzung

**Vertikaler 3D-Abschnitt zuerst:** Hauptbahnhof, ein Stück Innenstadt und Mainufer. Darin:
- ein spielbarer Charakter mit Kamera und Bewegung;
- ein kleiner, aber glaubwürdiger NPC-Alltag;
- ein vollständiges Fahrzeug mit Fahrphysik;
- eine abgeschlossene erste Mission mit Start, Ziel, Dialog und Belohnung;
- ein betretbares Gebäude;
- Tag-/Nacht-Beleuchtung und grundlegende Audioatmosphäre.

Erst wenn dieser Abschnitt stabil läuft, wird die Stadt erweitert. Ziel ist eine echte, testbare Windows-Paketierung mit integrierter Laufzeit. Eine solche EXE existiert derzeit noch nicht.

## 8. Leistungsziel

Die RTX-3060-Ti-Klasse wird als Entwicklungsziel berücksichtigt. Fotorealismus muss mit Streaming, LODs, Nanite wo geeignet, begrenzter NPC-Simulation und skalierbaren Beleuchtungs-/Effektoptionen kombiniert werden. Eine riesige Stadt mit maximalen Details überall wäre kein realistisches erstes Ziel.
