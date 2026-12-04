/*
 * config.h – Einstellungen für 01_ServoTest
 * ------------------------------------------------------------
 * Hier stehen ALLE Werte, die man anpassen will. Das Hauptprogramm
 * (01_ServoTest.ino) muss man dafür nicht anfassen.
 *
 * Neuer Begriff "#if / #elif" (Präprozessor): Diese Zeilen wertet der
 * Compiler VOR dem Übersetzen aus. So wählt er je nach Chip den
 * passenden Block. Die Arduino-Umgebung setzt CONFIG_IDF_TARGET_...
 * automatisch, je nachdem welches Board in der IDE ausgewählt ist.
 */
#pragma once   // verhindert, dass die Datei doppelt eingebunden wird

// ---------- Board-Erkennung ----------
#if defined(CONFIG_IDF_TARGET_ESP32S3)
  #define BOARD_NAME "ESP32-S3"          // 8 PWM-Kanäle (LEDC)
#elif defined(CONFIG_IDF_TARGET_ESP32)
  #define BOARD_NAME "ESP32 (klassisch)" // 16 PWM-Kanäle (LEDC)
#else
  #error "Dieser Sketch ist nur für ESP32 und ESP32-S3 getestet."
#endif

// ---------- Verkabelung ----------
// Servo 1: Signal (orange) -> GPIO 23 (klassischer ESP32) bzw. GPIO 4 (ESP32-S3)
//          Plus   (rot)    -> +5 V EXTERNES Netzteil (nicht 5-V-Pin des ESP32!)
//          Minus  (braun)  -> GND Netzteil; GND Netzteil mit GND ESP32 verbinden
// Pin je nach Board (beim klassischen ESP32 ist der Servo an P23 angeschlossen).
// Achtung: Den GPIO 23 gibt es auf dem ESP32-S3 nicht, deshalb dort GPIO 4.
#if defined(CONFIG_IDF_TARGET_ESP32S3)
  const int SERVO_PIN = 4;
#else
  const int SERVO_PIN = 23;
#endif

// ---------- Servo-Signal ----------
// Ein Servo erwartet alle 20 ms (= 50 Hz) einen Puls. Die Pulslänge
// bestimmt den Winkel: ca. 500 µs = 0°, ca. 2500 µs = 180°.
// Jeder Servo ist etwas anders -> in Schritt 3 kalibrieren wir das genau.
const int SERVO_FREQUENZ_HZ = 50;
const int PULS_MIN_US       = 500;   // Pulsbreite bei 0°
const int PULS_MAX_US       = 2500;  // Pulsbreite bei 180°

// ---------- Software-Winkelgrenzen ----------
// Schutz für die Mechanik: Der Code fährt NIE außerhalb dieser Grenzen,
// auch wenn weiter unten ein falscher Wert eingetragen wird.
const float WINKEL_GRENZE_MIN = 10.0;
const float WINKEL_GRENZE_MAX = 170.0;

// ---------- Testbewegung ----------
const float WINKEL_A      = 30.0;   // Endpunkt 1 in Grad
const float WINKEL_B      = 150.0;  // Endpunkt 2 in Grad
const uint32_t FAHRZEIT_MS = 2000;  // so lange dauert eine Fahrt A->B (langsam = größer)
const uint32_t PAUSE_MS    = 1000;  // Wartezeit an jedem Endpunkt

// ---------- Timing ----------
const uint32_t TAKT_MS        = 20;   // alle 20 ms neue Servoposition berechnen
const uint32_t AUSGABE_MS     = 200;  // alle 200 ms Winkel im Monitor ausgeben
const uint32_t BAUDRATE       = 115200;
