/*
 * 00_Hallo – Toolchain-Test für den ESP32-S3
 * ------------------------------------------------------------
 * Zweck: Prüfen, ob Arduino IDE, Boardpaket, USB-Kabel und Upload
 *        funktionieren – noch OHNE Servo und ohne Verkabelung.
 *
 * Was passiert:
 *   - Der ESP32 meldet sich einmal mit Chip-Infos im Seriellen Monitor.
 *   - Danach schreibt er jede Sekunde einen Zähler, OHNE delay().
 *
 * Neue Begriffe:
 *   - setup(): läuft genau einmal nach dem Einschalten/Reset.
 *   - loop():  läuft danach immer wieder, endlos (wie eine SPS-Zyklus).
 *   - Serial:  die serielle Schnittstelle über USB. Damit schreibt der
 *              ESP32 Text an den PC (Serieller Monitor).
 *   - Baudrate: Übertragungsgeschwindigkeit in Bit/s. Sketch und
 *              Serieller Monitor müssen dieselbe Zahl haben (115200).
 *   - millis(): Millisekunden seit dem Start. Damit messen wir Zeit,
 *              ohne das Programm anzuhalten ("nicht-blockierend").
 */

// ---------- Einstellungen ----------
const uint32_t BAUDRATE      = 115200;  // muss zum Seriellen Monitor passen
const uint32_t INTERVALL_MS  = 1000;    // alle 1000 ms eine Ausgabe

// ---------- Variablen ----------
uint32_t letzteAusgabeMs = 0;  // Zeitpunkt der letzten Ausgabe
uint32_t zaehler         = 0;  // wird jede Sekunde um 1 erhöht

void setup() {
  Serial.begin(BAUDRATE);
  delay(500);  // kurz warten, bis der Serielle Monitor bereit ist
               // (einmalig im setup() ist delay() unkritisch)

  Serial.println();
  Serial.println("=== Roboterhand: Toolchain-Test ===");
  Serial.print("Chip:      "); Serial.println(ESP.getChipModel());
  Serial.print("CPU-Takt:  "); Serial.print(ESP.getCpuFreqMHz()); Serial.println(" MHz");
  Serial.print("Flash:     "); Serial.print(ESP.getFlashChipSize() / (1024 * 1024)); Serial.println(" MB");
  Serial.println("Wenn du das liest, funktioniert der Upload. :-)");
}

void loop() {
  // Nicht-blockierendes Warten: Wir fragen nur "Ist die Zeit schon um?"
  // und machen sonst sofort weiter. So kann loop() später nebenbei
  // Servos bewegen, Sensoren lesen usw.
  uint32_t jetzt = millis();
  if (jetzt - letzteAusgabeMs >= INTERVALL_MS) {
    letzteAusgabeMs = jetzt;
    zaehler++;
    Serial.print("Laufzeit: ");
    Serial.print(zaehler);
    Serial.println(" s");
  }
}
