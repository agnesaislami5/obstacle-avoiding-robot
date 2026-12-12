#include <LiquidCrystal.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Noise sensor pin
#define SOUND_PIN A2

void setup() {

  lcd.begin(16, 2);

  // Set noise sensor pin
  pinMode(SOUND_PIN, INPUT);
  lcd.print("Noise Level:");
}

void loop() {

  unsigned long startMillis = millis();
  unsigned int signalMax = 0;
  unsigned int signalMin = 1023;

  // Sample for 100ms (important for KY-038)
  while (millis() - startMillis < 100) {

    int sample = analogRead(SOUND_PIN);

    if (sample > signalMax) {
      signalMax = sample;
    }
    if (sample < signalMin) {
      signalMin = sample;
    }
  }

  int peakToPeak = signalMax - signalMin;

  // KY-038 usually gives small amplitude → scale it
  int dB = peakToPeak * 2;  

  if (dB < 30) dB = 30;   // minimum display
  if (dB > 100) dB = 100; // maximum display

  lcd.setCursor(0, 1);
  lcd.print(" ");
  lcd.print(dB);
  lcd.print(" dB   ");

  delay(150);
}
