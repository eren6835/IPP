# Auspacken & Einrichten

> [!VORSCHLAG]
> Dieses Level ist ein Vorschlag: Bevor der erste Servo zuckt, sollte die Software laufen. So trennen wir Software-Probleme (Treiber, Port) von Hardware-Problemen (Strom, Kabel).

## Das lernst du

- Was in der Box ist und wofür jedes Teil gut ist
- Wie du die Arduino IDE für den ESP32 einrichtest
- Wie du einen Sketch hochlädst und im **Seriellen Monitor** Ausgaben liest

## Das brauchst du

- Laptop (Windows, macOS oder Linux)
- ESP32-Board aus der Box
- USB-Kabel aus der Box (wichtig: ein **Datenkabel**, kein reines Ladekabel)

## Schritt für Schritt

- [ ] Box auspacken und Inhalt mit der Teileliste vergleichen
- [ ] Arduino IDE 2.x von [arduino.cc/en/software](https://www.arduino.cc/en/software) installieren
- [ ] *Datei → Einstellungen → Zusätzliche Boardverwalter-URLs:* `https://espressif.github.io/arduino-esp32/package_esp32_index.json` eintragen
- [ ] Im *Boardverwalter* „esp32 by Espressif Systems“ installieren
- [ ] Im *Bibliotheksverwalter* „ESP32Servo“ installieren (brauchst du ab Level 1)
- [ ] ESP32 per USB anschließen, unter *Werkzeuge → Board* „ESP32S3 Dev Module“ und den passenden *Port* wählen
- [ ] Sketch [`00_Hallo`](../sketches/00_Hallo/00_Hallo.ino) öffnen und hochladen (Pfeil-Button)
- [ ] Seriellen Monitor öffnen (115200 Baud) und die Begrüßung lesen

> [!TIP]
> Die Kopfzeilen im Monitor verpasst? Drück die **RST**- bzw. **EN**-Taste am Board. Dann startet das Programm neu.

So sollte die Ausgabe aussehen:

```text
=== Roboterhand: Toolchain-Test ===
Chip:      ESP32-S3
CPU-Takt:  240 MHz
Wenn du das liest, funktioniert der Upload. :-)
Laufzeit: 1 s
Laufzeit: 2 s
```

## Wenn es nicht klappt

| Symptom | Ursache / Lösung |
|---|---|
| Kein Port sichtbar | Ladekabel statt Datenkabel, oder Treiber für den USB-Chip (CP210x / CH343) fehlt |
| Upload hängt bei „Connecting…“ | **BOOT**-Taste gedrückt halten, bis „Writing…“ erscheint |
| Zeichensalat im Monitor | Baudrate im Monitor ist nicht 115200 |
| Monitor bleibt leer | Falscher Port, oder RST drücken |

## Mini-Challenge

Ändere im Sketch den Begrüßungstext auf deinen Namen und lade ihn erneut hoch.
