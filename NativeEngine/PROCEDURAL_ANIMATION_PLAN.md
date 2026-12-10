# Frankfurt Life – prozedurale Animationsbausteine

Dieser eigenständige C++20-Baustein ist als Grundlage für NPC-Animationen vorgesehen. Er berechnet Posewerte für fünf Zustände: Idle, Walk, Run, Assist und ParamedicWork. Dazu gehören Bein- und Armbewegung, Körperwippen, Vorneigung und Kopfbewegung.

## Integrationsstatus

- [x] Eigenständiger Bewegungsbaustein für Idle, Walk, Run, Helfen und Sanitäter-Arbeit angelegt.
- [ ] An sichtbare NPC-Modelle der Szene anbinden.
- [ ] Geriggte GLB-Charaktere und echte Animationsclips importieren.
- [ ] Fußkontakt, Übergänge, Blickziele und Kollisionsreaktionen ergänzen.

Die Posewerte sind Animationsdaten, noch keine sichtbare Animation im laufenden Spiel. Erst nach Einbindung in den Renderer bewegen sich die Charaktere damit. Die aktuelle Szene verwendet weiterhin einfache geometrische Figuren.
