/*
 * 01_ServoTest – ein Servo fährt ruckfrei zwischen zwei Winkeln hin und her
 * ------------------------------------------------------------
 * Läuft auf ESP32-S3 und klassischem ESP32. Einstellungen: config.h
 *
 * Neue Begriffe:
 *   - PWM (Pulsweitenmodulation): ein Rechtecksignal, bei dem die Länge
 *     des "an"-Pulses die Information trägt. Beim Servo: Pulslänge = Winkel.
 *   - Easing: Die Bewegung startet langsam, wird schneller und bremst
 *     am Ende wieder ab. Das wirkt ruckfrei und schont das Getriebe.
 *     Wir nutzen eine Sinus-/Kosinus-Rampe.
 *   - Zustandsautomat: Das Programm merkt sich, in welcher Phase es ist
 *     (FAHREN oder PAUSE), und entscheidet bei jedem loop()-Durchlauf neu.
 *     So braucht es kein langes delay() und blockiert nichts.
 */
#include <ESP32Servo.h>   // Bibliothek "ESP32Servo" (Bibliotheksverwalter)
#include "config.h"

Servo servo;

// ---------- Zustand der Bewegung ----------
enum Phase { FAHREN, PAUSE };   // die zwei möglichen Phasen
Phase phase = FAHREN;

float startWinkel = WINKEL_A;   // wo die aktuelle Fahrt beginnt
float zielWinkel  = WINKEL_B;   // wo sie endet
float aktWinkel   = WINKEL_A;   // aktuelle Position (für die Ausgabe)

uint32_t phaseStartMs   = 0;    // wann die aktuelle Phase begonnen hat
uint32_t letzterTaktMs  = 0;
uint32_t letzteAusgabeMs = 0;

// Winkel begrenzen (Schutz der Mechanik)
float begrenzeWinkel(float winkel) {
  return constrain(winkel, WINKEL_GRENZE_MIN, WINKEL_GRENZE_MAX);
}

// Winkel (0..180°) in Pulsbreite (µs) umrechnen und an den Servo schicken.
// Wir arbeiten mit µs statt ganzen Grad -> feinere, ruhigere Bewegung.
void fahreAufWinkel(float winkel) {
  winkel = begrenzeWinkel(winkel);
  int puls = PULS_MIN_US + (int)((PULS_MAX_US - PULS_MIN_US) * winkel / 180.0f + 0.5f);
  servo.writeMicroseconds(puls);
  aktWinkel = winkel;
}

// Easing: macht aus einem linearen Fortschritt t (0..1) eine weiche Kurve.
// Kosinus-Rampe: Steigung am Anfang und Ende = 0 -> kein Ruck.
float easing(float t) {
  return 0.5f - 0.5f * cosf(PI * t);
}

void setup() {
  Serial.begin(BAUDRATE);
  delay(500);
  Serial.println();
  Serial.println("=== 01_ServoTest ===");
  Serial.print("Board: "); Serial.println(BOARD_NAME);
  Serial.print("Servo an GPIO "); Serial.println(SERVO_PIN);

  servo.setPeriodHertz(SERVO_FREQUENZ_HZ);             // 50 Hz = alle 20 ms ein Puls
  servo.attach(SERVO_PIN, PULS_MIN_US, PULS_MAX_US);   // Pin + Pulsbereich festlegen

  fahreAufWinkel(WINKEL_A);    // Startposition
  Serial.print("Startposition: "); Serial.print(WINKEL_A, 0); Serial.println(" Grad");

  // Erst eine Pause an der Startposition, damit der Servo sicher dort ist
  phase = PAUSE;
  phaseStartMs = millis();
}

void loop() {
  uint32_t jetzt = millis();

  // ---- 1) Bewegung: alle TAKT_MS neu berechnen ----
  if (jetzt - letzterTaktMs >= TAKT_MS) {
    letzterTaktMs = jetzt;
    uint32_t vergangen = jetzt - phaseStartMs;

    if (phase == FAHREN) {
      float t = (float)vergangen / FAHRZEIT_MS;   // Fortschritt 0..1
      if (t >= 1.0f) {
        // Ziel erreicht -> Pause
        fahreAufWinkel(zielWinkel);
        Serial.print("Ziel erreicht: "); Serial.print(zielWinkel, 0); Serial.println(" Grad -> Pause");
        phase = PAUSE;
        phaseStartMs = jetzt;
      } else {
        float winkel = startWinkel + (zielWinkel - startWinkel) * easing(t);
        fahreAufWinkel(winkel);
      }
    } else { // PAUSE
      if (vergangen >= PAUSE_MS) {
        // Richtung umdrehen und neue Fahrt starten
        startWinkel = aktWinkel;
        zielWinkel  = (startWinkel == WINKEL_A) ? WINKEL_B : WINKEL_A;  // zum anderen Ende
        Serial.print("Fahre von "); Serial.print(startWinkel, 0);
        Serial.print(" nach ");     Serial.print(zielWinkel, 0); Serial.println(" Grad");
        phase = FAHREN;
        phaseStartMs = jetzt;
      }
    }
  }

  // ---- 2) Ausgabe: alle AUSGABE_MS den aktuellen Winkel zeigen ----
  if (phase == FAHREN && jetzt - letzteAusgabeMs >= AUSGABE_MS) {
    letzteAusgabeMs = jetzt;
    Serial.print("  Winkel: "); Serial.println(aktWinkel, 1);
  }

  // Hier ist Platz für weitere Aufgaben (Sensoren, zweiter Finger ...),
  // weil loop() nirgends blockiert.
}
