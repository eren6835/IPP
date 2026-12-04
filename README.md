# Roboterhand – Firmware & Lernkit-Website

Firmware für die humanoide Roboterhand (IPP, Team Automatisierung).
Zielplattform: **ESP32-S3-DevKitC-1**, Arduino IDE 2.x, Bibliothek **ESP32Servo**.

## Website (Learning Journey)

Die Website, auf die der QR-Code in der Box zeigt, liegt in [`website/`](website/).
Wie man sie bearbeitet und lokal anschaut, steht in [`website/README.md`](website/README.md).

## Ordnerstruktur

```
Roboterhand/
├── README.md              ← diese Datei (Überblick, Toolchain, Verkabelung)
├── index.html             ← leitet auf website/ weiter (für GitHub Pages)
├── website/               ← Lernkit-Website (Landingpage + Level), siehe website/README.md
├── docs/
│   └── Checklisten.md     ← Checkliste pro Schritt (Verkabelung, Upload, Fehler)
└── sketches/              ← ein Ordner pro Lernlevel / Testschritt
    ├── 00_Hallo/          ← Toolchain-Test, ohne Servo
    ├── 01_ServoTest/      ← (Schritt 2) 1 Servo ruckfrei hin und her
    ├── 02_Kalibrierung/   ← (Schritt 3) Winkel/µs per Seriellem Monitor
    └── 03_Gesten/         ← (Schritt 4) 2 Servos, Gesten als Datenstruktur
```

**Arduino-Regel:** Ein Sketch-Ordner muss genauso heißen wie seine `.ino`-Datei
(`00_Hallo/00_Hallo.ino`). Alle Dateien im selben Ordner (z. B. `config.h`)
werden automatisch mitkompiliert und erscheinen in der IDE als Tabs.

**Aufbau jedes Sketches (ab Schritt 2):**
- `XX_Name.ino` – Hauptprogramm (`setup()` und `loop()`)
- `config.h` – alle Einstellungen an einer Stelle: Pins, Pulsbreiten,
  Winkelgrenzen, Kalibrierwerte. Wer nur Werte anpassen will, ändert nur diese Datei.

Jeder Sketch ist bewusst eigenständig (kein gemeinsamer Bibliotheksordner),
damit Studierende jedes Level einzeln öffnen und hochladen können.

## Toolchain einrichten (einmalig)

1. Arduino IDE 2.x installieren.
2. *Datei → Einstellungen → Zusätzliche Boardverwalter-URLs:*
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. *Boardverwalter* → „esp32 by Espressif Systems" installieren.
4. *Bibliotheksverwalter* → „ESP32Servo" (von Kevin Harrington / madhephaestus) installieren.
5. *Werkzeuge → Board:* „ESP32S3 Dev Module", *Port:* den COM-Port des USB-Anschlusses **„UART"** am Board.

## Verkabelung (Stand Testphase)

| Was                     | Anschluss                                   |
|-------------------------|---------------------------------------------|
| Servo 1 Signal (orange) | GPIO 4                                      |
| Servo 2 Signal (orange) | GPIO 5                                      |
| Servo + (rot)           | **+5 V externes Netzteil** (NICHT 5-V-Pin des ESP32) |
| Servo – (braun/schwarz) | GND Netzteil                                |
| GND Netzteil            | GND ESP32 (**gemeinsame Masse**, sonst zuckt der Servo nur) |
| Elko 470–2200 µF ≥10 V  | parallel zu +5 V / GND Netzteil, **Polung beachten** (Minus-Streifen an GND) |
| später PCA9685 (I²C)    | SDA = GPIO 8, SCL = GPIO 9                  |

Warum externes Netzteil? Ein MG90S zieht beim Anlaufen/Blockieren kurz bis ca. 0,7–1 A.
Das schafft der USB-Port nicht sauber; der ESP32 würde sich resetten.
