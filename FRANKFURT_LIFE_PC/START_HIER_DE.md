# FRANKFURT LIFE – PC-Prototyp 0.1

## Starten

1. Lade `FrankfurtLife.html` herunter.
2. Öffne die Datei per Doppelklick mit Microsoft Edge, Chrome oder Firefox.
3. Klicke auf **SPIEL STARTEN**.
4. Steuerung: **WASD/Pfeiltasten** bewegen, **E** interagieren, **F** Smartphone, **Shift** schneller gehen.

Es ist keine Unreal Engine, keine andere Game-Engine, kein Installer und keine zusätzliche Laufzeit nötig. Die einzelne HTML-Datei enthält Spielcode, Gestaltung und gezeichnete Platzhaltergrafiken. Sie funktioniert lokal und benötigt keine Internetverbindung.

## Inhalt dieses Builds

- Abendliche, stilisierte Frankfurt-Spielkarte mit Main, Brücken, Straßen, Gebäuden und Stadtteil-Beschriftungen.
- Bewegliche Spielfigur, einfache Passanten und Straßenfahrzeuge.
- Erstes Tutorial / Kurierauftrag: Hauptbahnhof, Innenstadt und Osthafen.
- Smartphone-Fenster mit Karte, Kontostand und Mobilitätsinfo.
- Lokaler Spielstand im Browser (`localStorage`).

## Ehrlicher Entwicklungsstand

Das ist ein **früher 2D-Prototyp**, kein fertiges 3D-Open-World-Spiel. Die Grafik ist selbst gezeichnet und stilisiert; es wurden keine fremden 3D-Modelle, Installer oder ausführbaren Dateien eingebunden. Noch nicht enthalten sind echte Frankfurter 3D-Gebäude, begehbare Innenräume, vollwertiger ÖPNV, Fahrzeugsteuerung, umfangreiche Missionen, realistische Wasserphysik oder ausgebaute NPC-KI. Diese Systeme müssen schrittweise ergänzt und getestet werden.

## Sicherheits- und Datenschutz-Hinweise

- Eine einzelne lokale HTML-Datei, keine externen Bibliotheken und keine externen Bild-/Audio-Dateien.
- Die Content-Security-Policy blockiert Netzwerkverbindungen (`connect-src 'none'`).
- Der Spielcode verwendet keine `fetch`-Aufrufe, keine dynamischen Code-Ausführer (`eval`/`Function`) und lädt keine EXE-/DLL-Dateien.
- Spielstand und Geldbetrag werden nur lokal im Browser gespeichert.
- Das ist eine technische Prüfung des enthaltenen Quelltexts, **keine Garantie für absolute Virenfreiheit** und kein unabhängiger Antivirus-Zertifizierungsbericht. Lass heruntergeladene Dateien bei Bedarf zusätzlich von Windows-Sicherheit prüfen.

## Tests / bekannte Grenzen

Der Quelltext ist auf eine einzelne Datei und fehlende externe Netzwerkabhängigkeiten ausgelegt. Er wurde hier nicht auf deinem Windows-PC in allen Browsern ausgeführt. Bitte melde Fehler mit Browser und genauer Beschreibung. Das Spiel benötigt einen modernen Browser mit Canvas-Unterstützung.
