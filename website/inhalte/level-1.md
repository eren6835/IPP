# Servo ansteuern

In diesem Level bringst du den ersten Finger zum Bewegen. Jeder Finger der Roboterhand wird über eine **Sehne** (ein dünnes Seil) von einem **Servo** gezogen, ähnlich wie bei deinen eigenen Fingern die Sehnen von den Muskeln im Unterarm.

## Das lernst du

- Wie ein Servo funktioniert (Pulsbreite → Winkel)
- Warum Servos ein **eigenes Netzteil** brauchen und was „gemeinsame Masse“ heißt
- Wie du einen Servo ruckfrei bewegst
- Wie du jeden Finger einzeln kalibrierst und ansteuerst

## Das brauchst du

- Alles aus Level 0
- Servo (MG90S oder SG90) und das **5-V-Netzteil** aus der Box
- Steckbrett, Kabel, Elko (Kondensator 470–2200 µF)

## Wie funktioniert ein Servo?

Ein Servo bekommt alle 20 ms (also 50-mal pro Sekunde) einen kurzen Puls. **Die Länge des Pulses bestimmt den Winkel:** ca. 500 µs entsprechen 0°, ca. 2500 µs entsprechen 180°. Im Servo sitzt ein kleiner Regler, der den Motor so lange dreht, bis der Winkel stimmt.

## 1a: Verkabeln

<figure>
  <img src="assets/img/verkabelung.svg" alt="Verkabelung: Servo-Plus und -Minus am externen 5-V-Netzteil, Signal an GPIO 4 des ESP32, Netzteil-GND mit ESP32-GND verbunden">
  <figcaption>Servo-Strom kommt vom Netzteil, das Signal vom ESP32. Die beiden GND sind verbunden.</figcaption>
</figure>

| Servo-Kabel | Anschluss |
|---|---|
| Orange (Signal) | GPIO 4 am ESP32-S3 (klassischer ESP32: GPIO 23) |
| Rot (+) | **+5 V vom externen Netzteil** |
| Braun/Schwarz (–) | GND vom Netzteil |
| – | **GND Netzteil mit GND ESP32 verbinden** |

> [!WARNING]
> **Den Servo nicht über USB bzw. den 5-V-Pin des ESP32 versorgen!** Ein MG90S zieht beim Anlaufen kurz bis zu ca. 1 A. Das schafft der USB-Port nicht: Der ESP32 startet dann einfach neu oder der Servo zuckt nur. Wir hatten genau dieses Problem beim Bau der Hand. Die Lösung ist ein externes 5-V-Netzteil mit **gemeinsamer Masse**.

> [!NOTE]
> **Was heißt „gemeinsame Masse“?** Der ESP32 sagt dem Servo per Spannung „jetzt Puls“. Spannung ist aber immer ein Unterschied zwischen zwei Punkten. Damit Servo und ESP32 vom gleichen Nullpunkt aus messen, müssen ihre GND-Leitungen verbunden sein.

- [ ] Strom aus, dann Servo, Netzteil und ESP32 nach Tabelle verkabeln
- [ ] Elko parallel zu +5 V und GND stecken (Minus-Streifen an GND!)
- [ ] Verkabelung mit der Checkliste vergleichen, erst dann Netzteil einschalten

## 1b: Erster Servo-Test

- [ ] Sketch [`01_ServoTest`](../sketches/01_ServoTest/01_ServoTest.ino) öffnen und hochladen
- [ ] Der Servo fährt weich zwischen 30° und 150° hin und her
- [ ] In [`config.h`](../sketches/01_ServoTest/config.h) die Werte `WINKEL_A`, `WINKEL_B` und `FAHRZEIT_MS` ändern und beobachten, was passiert

Das Herzstück ist diese Funktion: Sie rechnet einen Winkel in eine Pulsbreite um.

```cpp
void fahreAufWinkel(float winkel) {
  winkel = begrenzeWinkel(winkel);   // Schutz der Mechanik
  int puls = PULS_MIN_US + (int)((PULS_MAX_US - PULS_MIN_US) * winkel / 180.0f + 0.5f);
  servo.writeMicroseconds(puls);
}
```

> [!TIP]
> **Warum ruckfrei?** Der Sketch benutzt „Easing“: Die Bewegung startet langsam, wird schneller und bremst wieder ab. Das sieht natürlicher aus und schont Getriebe und Sehnen.

## 1c: Kalibrieren

Jeder Servo und jeder Finger ist etwas anders. Damit kein Finger gegen einen Anschlag fährt, bestimmst du für jeden Finger die Winkel für **offen** und **geschlossen**.

- [ ] Servohorn erst jetzt mit der Fingermechanik verbinden
- [ ] Kalibrier-Sketch hochladen und im Seriellen Monitor Winkel eintippen
- [ ] Für jeden Finger „offen“ und „geschlossen“ notieren und in `config.h` eintragen

> [!VORSCHLAG]
> Kalibrier-Sketch `02_Kalibrierung` (Winkel per Seriellem Monitor eintippen, Werte als Tabelle ausgeben) ist geplant, aber noch nicht fertig.

## 1d: Alle fünf Finger einzeln

- [ ] Alle Servos anschließen (eigener Pin pro Servo oder später über die PCA9685-Platine)
- [ ] Jeden Finger nacheinander öffnen und schließen

## Challenge

> [!VORSCHLAG]
> Weitere Ideen für dieses Level:
> - **Poti-Finger:** Mit einem Drehpotentiometer einen Finger stufenlos steuern (Einstieg in analoge Eingänge).
> - **Geschwindigkeit messen:** Wie lange braucht ein Finger von offen nach zu? Wie wirkt sich `FAHRZEIT_MS` aus?
> - **Stromfresser finden:** Mit einem Multimeter den Strom messen, wenn der Finger blockiert wird. Danach versteht man das Netzteil sofort.
