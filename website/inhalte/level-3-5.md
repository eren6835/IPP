# Fernsteuerung vom Laptop

> [!VORSCHLAG]
> Dieses Zwischenlevel ist ein Vorschlag. Für Level 4 (Kamera) und Level 5 (EMG) muss die Hand Befehle von außen annehmen können. Wenn man das vorher einzeln lernt, sind die nächsten Level viel weniger auf einmal.

## Das lernst du

- Wie ESP32 und Laptop Daten austauschen (über USB-Seriell oder WLAN)
- Ein einfaches **Befehlsprotokoll** entwerfen
- Die Hand live per Schieberegler steuern

## 3½a: Befehle über den Seriellen Monitor

Die Hand versteht kurze Textbefehle, jeweils eine Zeile:

```text
F 0 50 80 80 80     → Finger auf 0/50/80/80/80 % (Daumen … Kleiner)
G Peace             → Geste "Peace" aus Level 2
```

- [ ] Sketch mit Befehlsauswertung hochladen
- [ ] Im Seriellen Monitor Befehle eintippen und die Hand bewegen
- [ ] Einen eigenen Befehl ergänzen (z. B. `S` für Geschwindigkeit)

## 3½b: Schieberegler im Browser

> [!VORSCHLAG]
> Zwei Wege, beide ohne zusätzliche Software:
> - **Web Serial:** Eine Seite auf dieser Website verbindet sich in Chrome/Edge direkt per USB mit dem ESP32. Fünf Schieberegler, fünf Finger.
> - **WLAN:** Der ESP32 öffnet einen eigenen WLAN-Hotspot mit kleiner Webseite. Das Handy wird zur Fernbedienung.

- [ ] Fünf Schieberegler steuern die fünf Finger live

## Challenge

- Was passiert, wenn du Befehle schneller schickst, als die Finger fahren können? Wie löst du das?
