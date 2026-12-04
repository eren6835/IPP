# Fehlerbehebung

Fehler gehören dazu. In diesem Level baust du typische Fehler **bewusst** ein, beobachtest, was passiert, und behebst sie wieder. So erkennst du sie später sofort, wenn sie dir aus Versehen passieren.

## Das lernst du

- Ein Symptom genau beschreiben, statt nur „geht nicht“ zu sagen
- Systematisch vorgehen: **Symptom → Vermutung → Test → Lösung**
- Die häufigsten Fehler bei Servos, Strom und Code erkennen

## So gehst du vor

Für jeden Fehler gilt:

1. **Einbauen:** Den Fehler genau wie beschrieben einbauen (Strom aus beim Umstecken!)
2. **Beobachten:** Was macht die Hand? Was steht im Seriellen Monitor?
3. **Notieren:** Symptom in eigenen Worten aufschreiben
4. **Beheben:** Fehler rückgängig machen und prüfen, dass wieder alles läuft

> [!WARNING]
> Nur die Fehler aus dieser Liste einbauen. Zum Beispiel ein Elko falsch herum oder 12 V am Servo können Bauteile **zerstören**.

## Fehler-Karten

### Fehler 1: Masse fehlt

- [ ] Die Verbindung GND Netzteil ↔ GND ESP32 abziehen

<details><summary>Was passiert und warum?</summary>

Der Serielle Monitor zeigt normale Ausgaben, aber der Servo bewegt sich nicht oder zuckt nur zufällig. Ohne gemeinsamen Nullpunkt kann der Servo das Signal nicht sauber lesen. **Lösung:** GND verbinden.

</details>

### Fehler 2: Servo am USB-Strom

- [ ] Servo-Plus statt ans Netzteil an den 5-V-Pin des ESP32 stecken (nur **ein** Servo!)

<details><summary>Was passiert und warum?</summary>

Oft läuft es kurz, dann startet der ESP32 neu. Im Monitor steht dann `rst:… brownout`. Der Servo zieht beim Anlaufen mehr Strom, als der USB-Port liefern kann. Die Spannung bricht ein, der ESP32 schützt sich durch einen Neustart. **Lösung:** Externes Netzteil, wie in Level 1.

</details>

### Fehler 3: Falscher Pin

- [ ] In `config.h` `SERVO_PIN` auf einen anderen Wert ändern, Kabel aber stecken lassen

<details><summary>Was passiert und warum?</summary>

Alles kompiliert, der Monitor sieht gut aus, aber der Servo bewegt sich nicht. Der Code sendet das Signal an einen Pin, an dem nichts hängt. **Lösung:** Pin im Code und Kabel am Board vergleichen.

</details>

### Fehler 4: Falsche Baudrate

- [ ] Im Seriellen Monitor 9600 statt 115200 Baud einstellen

<details><summary>Was passiert und warum?</summary>

Der Monitor zeigt Zeichensalat. Sender und Empfänger müssen gleich schnell „sprechen“. **Lösung:** Baudrate auf 115200 stellen.

</details>

### Fehler 5: Winkel außerhalb der Grenzen

- [ ] In `config.h` `WINKEL_GRENZE_MAX` auf 180 setzen und `WINKEL_B` auf 180

<details><summary>Was passiert und warum?</summary>

Der Finger fährt an den mechanischen Anschlag, der Servo brummt und wird warm. Das kostet Strom und kann Sehne oder Getriebe beschädigen. **Lösung:** Grenzen wieder zurücksetzen und den Finger kalibrieren (Level 1c).

</details>

### Fehler 6: `delay()` blockiert alles

- [ ] In `loop()` ein `delay(2000);` einbauen

<details><summary>Was passiert und warum?</summary>

Die Bewegung wird ruckelig und die Hand reagiert nicht mehr auf Eingaben. Während `delay()` macht der ESP32 nichts anderes. **Lösung:** Mit `millis()` arbeiten, wie im Sketch `01_ServoTest`.

</details>

> [!VORSCHLAG]
> Weitere Fehler-Karten, die gut zur Mechanik passen würden:
> - **Sehne zu locker / zu straff:** Finger schließt nicht ganz bzw. Servo brummt in der Ruhestellung
> - **Servohorn verdreht aufgesteckt:** Finger ist bei „offen“ halb geschlossen
> - **Bibliothek fehlt:** `ESP32Servo.h: No such file` beim Kompilieren
>
> Idee für Lehrende: Fehler als „Fehler-Box“ mit verdeckten Karten, Studierende bauen gegenseitig Fehler ein und suchen sie.

## Checkliste für den Notfall

Wenn sich nichts bewegt, prüfe in dieser Reihenfolge:

1. Netzteil an? LED leuchtet?
2. GND Netzteil und GND ESP32 verbunden?
3. Signalkabel am richtigen Pin?
4. Ausgabe im Seriellen Monitor (115200 Baud)?
5. Winkelgrenzen in `config.h` sinnvoll?
