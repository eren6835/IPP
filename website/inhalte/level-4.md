# Kamerasteuerung

Du hältst deine Hand vor die Laptopkamera, die Roboterhand macht die Bewegung nach. Dafür erkennt eine Software auf dem Laptop deine Finger und schickt die Fingerstellung an den ESP32.

## Das lernst du

- Wie Handerkennung per Kamera grundsätzlich funktioniert (Landmarks: 21 Punkte pro Hand)
- Aus Punkten einen **Beugewinkel pro Finger** berechnen
- Messwerte glätten, damit die Roboterhand nicht zittert
- Die Befehle aus Level 3½ von einem Programm statt von Hand schicken

## Das brauchst du

- Laptop mit Kamera
- Hand mit funktionierender Fernsteuerung (Level 3½)

## So funktioniert es

```text
Kamera → Handerkennung (21 Punkte) → Fingerwinkel berechnen
       → glätten → in 0–100 % umrechnen → per USB an ESP32 → Servos
```

## Schritt für Schritt

- [ ] Handerkennung starten und die erkannten Punkte im Kamerabild sehen
- [ ] Für einen Finger (Zeigefinger) einen Wert von 0 % (gestreckt) bis 100 % (gebeugt) ausrechnen
- [ ] Den Wert an die Roboterhand schicken: Ein Finger folgt deinem
- [ ] Alle fünf Finger übertragen
- [ ] Glättung einbauen (z. B. gleitender Mittelwert) und den Unterschied beobachten

> [!VORSCHLAG]
> **Welche Software?** Zwei Möglichkeiten zur Diskussion im Team:
> 1. **Direkt im Browser (empfohlen für Einsteiger):** Handerkennung mit MediaPipe in JavaScript, Verbindung zum ESP32 über Web Serial. Studierende müssen nichts installieren, die Seite könnte Teil dieser Website sein. Läuft in Chrome/Edge.
> 2. **Python:** MediaPipe + OpenCV + pyserial. Mehr Kontrolle, aber Python-Installation nötig.

> [!TIP]
> Gutes Licht und ein ruhiger Hintergrund machen die Erkennung deutlich stabiler.

## Wenn es nicht klappt

| Symptom | Ursache / Lösung |
|---|---|
| Roboterhand zittert | Messwerte stärker glätten, oder kleine Änderungen ignorieren (Totzone) |
| Hand reagiert verzögert | Weniger Befehle pro Sekunde schicken (z. B. 20 statt 60) |
| Port lässt sich nicht öffnen | Serieller Monitor der Arduino IDE ist noch offen und blockiert den Port |

## Challenge

- **Gesten erkennen statt nachmachen:** Die Kamera erkennt „Peace“ und die Hand antwortet mit „Daumen hoch“
- **Spiegeln:** Rechte oder linke Hand? Was musst du umrechnen?
