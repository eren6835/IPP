# EMG-Steuerung

Deine Muskeln erzeugen beim Anspannen winzige elektrische Signale. Ein **EMG-Sensor** (Elektromyografie) misst sie über Elektroden auf der Haut. In diesem Level steuerst du die Roboterhand mit deinen eigenen Muskeln.

## Das lernst du

- Was ein EMG-Signal ist und wie es aussieht
- Analoge Werte mit dem ESP32 einlesen (ADC)
- Ein verrauschtes Signal glätten (Hüllkurve) und mit einer **Schwelle** auswerten
- Einen Sensor für jede Person neu kalibrieren

## Das brauchst du

- EMG-Sensor und Klebe-Elektroden aus der Box
- Hand mit funktionierenden Gesten (Level 2)

> [!WARNING]
> **Sicherheit:** Während die Elektroden auf deiner Haut kleben, darf der Laptop **nicht am Netzteil** hängen. Betreibe ihn mit Akku. Elektroden nicht auf verletzter Haut anbringen. Der Sensor ist ein Lernwerkzeug, kein Medizinprodukt.

> [!VORSCHLAG]
> Das genaue Sensormodell steht noch nicht fest (z. B. MyoWare 2.0 oder ein vergleichbares Modul). Pins und Anschlussplan ergänzen, sobald der Sensor ausgewählt ist.

## Schritt für Schritt

- [ ] Haut am Unterarm reinigen, Elektroden nach Anleitung auf den Muskelbauch kleben
- [ ] Sensor anschließen: Signal an einen ADC-Pin des ESP32
- [ ] Rohsignal im **Seriellen Plotter** der Arduino IDE anschauen. Locker lassen, Faust machen, was ändert sich?
- [ ] Ruhewert und Wert bei maximaler Anspannung notieren (Kalibrierung)
- [ ] Schwelle festlegen: Über der Schwelle → Faust, darunter → offene Hand
- [ ] Statt nur auf/zu: Anspannung stufenlos auf 0–100 % abbilden

> [!TIP]
> Das Signal springt stark? Bilde einen Mittelwert über die letzten 50–100 Messungen. Das ist die „Hüllkurve“, und sie ist viel ruhiger.

## Wenn es nicht klappt

| Symptom | Ursache / Lösung |
|---|---|
| Signal ändert sich kaum | Elektroden nicht auf dem Muskel, oder Haut nicht gereinigt |
| Hand schaltet ständig hin und her | Schwelle zu nah am Ruhewert, oder zwei Schwellen benutzen (Hysterese) |
| Starkes Rauschen | Kabel kurz halten, Laptop vom Netzteil trennen, Elektroden erneuern |

## Challenge

- **Zwei Kanäle:** Mit zwei Sensoren (Beuger und Strecker) zwei verschiedene Gesten auslösen
- **Kraftanzeige:** Je stärker die Anspannung, desto mehr Finger schließen sich
