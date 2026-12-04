# Checklisten pro Schritt

## Schritt 1 – Toolchain-Test (`sketches/00_Hallo`)

**Verkabelung**
- [ ] Nur USB-Kabel am Anschluss „UART" des DevKitC-1. Noch kein Servo nötig.
- [ ] USB-Kabel ist ein Datenkabel (manche Kabel können nur laden).

**Upload**
- [ ] Werkzeuge → Board: „ESP32S3 Dev Module"
- [ ] Werkzeuge → Port: der neue COM-Port (Windows) bzw. `/dev/ttyUSB0`, `/dev/ttyACM0`, `/dev/cu.usbserial-…` (Linux/macOS)
- [ ] Hochladen (Pfeil-Button). Unten muss „Hard resetting via RTS pin…" stehen.

**Serieller Monitor (115200 Baud)**
```
=== Roboterhand: Toolchain-Test ===
Chip:      ESP32-S3
CPU-Takt:  240 MHz
Flash:     8 MB          (je nach Board-Variante 8 oder 16)
Wenn du das liest, funktioniert der Upload. :-)
Laufzeit: 1 s
Laufzeit: 2 s
...
```
Die Kopfzeilen verpasst? RESET-Taste („RST"/„EN") am Board drücken.

**Typische Fehler**
| Symptom | Ursache / Lösung |
|---|---|
| Kein Port sichtbar | Ladekabel statt Datenkabel; Treiber für den USB-UART-Chip (CP210x oder CH343) fehlt |
| „Failed to connect… Wrong boot mode" / Upload hängt bei „Connecting…" | BOOT-Taste gedrückt halten, bis „Writing…" erscheint, dann loslassen |
| Zeichensalat im Monitor | Baudrate im Monitor ≠ 115200 |
| Monitor bleibt leer | Falscher Port, oder Monitor erst nach dem Reset geöffnet → RST drücken |
| „ESP32Servo.h: No such file" | (erst ab Schritt 2 relevant) Bibliothek nicht installiert |

## Schritt 2 – Servo-Test (`sketches/01_ServoTest`)

**Board in der IDE:** klassischer ESP32 → „ESP32 Dev Module“, ESP32-S3 → „ESP32S3 Dev Module“. Der Code erkennt den Chip selbst.

**Verkabelung (Strom AUS beim Stecken)**
- [ ] Servo Signal (orange) → GPIO 23 (klassischer ESP32, Pin „P23“) bzw. GPIO 4 (ESP32-S3)
- [ ] Servo rot → +5 V externes Netzteil, Servo braun → GND Netzteil
- [ ] GND Netzteil ↔ GND ESP32 verbunden (gemeinsame Masse)
- [ ] Elko parallel zu 5 V/GND, Minus-Streifen an GND
- [ ] Servohorn noch NICHT an der Fingermechanik (erst nach Kalibrierung in Schritt 3)

**Upload:** wie Schritt 1. Netzteil vor oder nach dem Upload einschalten ist egal.

**Serieller Monitor (115200 Baud)**
```
=== 01_ServoTest ===
Board: ESP32 (klassisch)
Servo an GPIO 23
Startposition: 30 Grad
Fahre von 30 nach 150 Grad
  Winkel: 31.2
  Winkel: 40.8
  ...
Ziel erreicht: 150 Grad -> Pause
Fahre von 150 nach 30 Grad
...
```
Der Servo fährt in ca. 2 s weich (langsam anfahren, schneller, langsam abbremsen) hin, wartet 1 s, fährt zurück.

**Typische Fehler**
| Symptom | Ursache / Lösung |
|---|---|
| Ausgabe stimmt, Servo bewegt sich nicht | Netzteil aus, oder gemeinsame Masse fehlt |
| Servo zittert/brummt stark | Masse fehlt/wackelt, Netzteil zu schwach, Elko fehlt |
| ESP32 startet neu („rst:…brownout“) | Servo hängt am 5-V-Pin/USB des ESP32 statt am Netzteil |
| Servo fährt bis zum Anschlag und brummt | Pulsbreite außerhalb seines Bereichs → in Schritt 3 kalibrieren |
| „ESP32Servo.h: No such file“ | Bibliothek ESP32Servo nicht installiert |
