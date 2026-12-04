# Gesten programmieren

Jetzt bewegt sich nicht mehr nur ein Finger, sondern die ganze Hand. Eine **Geste** ist nichts anderes als eine Liste von Fingerpositionen, die gleichzeitig angefahren werden.

## Das lernst du

- Gesten als **Datenstruktur** beschreiben statt als langen Code
- Mehrere Servos **gleichzeitig** und ruckfrei bewegen (ohne `delay()`)
- Gesten zu **Abläufen** (Sequenzen) verketten, die in einer Endlosschleife laufen

## Das brauchst du

- Kalibrierte Hand aus Level 1 (alle fünf Finger)
- Externes Netzteil (bei fünf Servos noch wichtiger!)

## 2a: Eine Geste als Daten

Statt für jede Geste neuen Code zu schreiben, beschreiben wir sie in einer Tabelle. 0 heißt „Finger offen“, 100 heißt „Finger ganz geschlossen“:

```cpp
struct Geste {
  const char* name;
  uint8_t daumen, zeige, mittel, ring, klein;   // 0 = offen, 100 = zu
};

const Geste GESTEN[] = {
  { "Offene Hand",  0,   0,   0,   0,   0 },
  { "Faust",       100, 100, 100, 100, 100 },
  { "Daumen hoch",  0,  100, 100, 100, 100 },
  { "Peace",       100,  0,   0,  100, 100 },
  { "Rock",        100,  0,  100, 100,  0  },
};
```

Prozent statt Grad hat einen Vorteil: Die Kalibrierwerte aus Level 1 rechnen jeden Prozentwert in den richtigen Winkel für genau diesen Finger um.

- [ ] Sketch `03_Gesten` öffnen und hochladen
- [ ] Die Hand zeigt alle Gesten nacheinander
- [ ] Eine **eigene Geste** in die Tabelle eintragen

> [!VORSCHLAG]
> Der Sketch `03_Gesten` ist geplant (siehe Ordnerstruktur im Repo), aber noch nicht fertig. Die Datenstruktur oben ist ein Vorschlag dafür.

## 2b: Alle Finger gleichzeitig

Wenn jeder Finger mit `delay()` nacheinander fährt, wirkt die Hand roboterhaft. Besser: Alle Finger starten gleichzeitig und kommen gleichzeitig an. Dafür berechnet `loop()` alle 20 ms für **jeden** Finger die nächste Zwischenposition (wie das Easing aus Level 1, nur fünfmal).

- [ ] Fahrzeit einer Geste ändern und beobachten
- [ ] Ausprobieren: Was passiert, wenn alle fünf Servos gleichzeitig loslaufen? (Tipp: Strom!)

## 2c: Gesten-Abläufe

- [ ] Eine Sequenz bauen: Zählen von 1 bis 5
- [ ] Die Sequenz in einer Endlosschleife laufen lassen, ruckfrei und eindeutig erkennbar

## Challenge

> [!VORSCHLAG]
> Ideen für weitere Gesten und Aufgaben:
> - **Winken:** Hand öffnen und Finger wellenförmig nacheinander beugen
> - **Countdown:** 5 → 0 zählen, am Ende Faust
> - **Gesten per Tastendruck:** Den BOOT-Taster des ESP32 nutzen, um zur nächsten Geste zu springen
> - **Fingeralphabet:** Einzelne Buchstaben des Fingeralphabets nachstellen (mit der Mechanik nicht alle möglich, gute Diskussion über Freiheitsgrade!)
