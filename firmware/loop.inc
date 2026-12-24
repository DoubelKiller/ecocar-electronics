// Team sketch_mar24a.ino, lines 44–77, as shown on slide 4 of AF5.
// Partial listing. The image ends inside the outer hazard branch.
void loop() {
  unsigned long currentMillis = millis();

  // Læsning af signaler. Ved INPUT_PULLUP er logikken inverteret:
  // LOW = aktiv tilstand (f.eks. knap trykket ned)
  bool brakePressed    = (digitalRead(brakeInputPin) == LOW);
  bool leftActive      = (digitalRead(leftInputPin) == LOW);
  bool rightActive     = (digitalRead(rightInputPin) == LOW);
  bool tailLightActive = (digitalRead(tailLightInputPin) == LOW);

  // ========== Logik for baglys og bremselys ==========
  if (tailLightActive || brakePressed) {
    if (brakePressed) {
      // Når bremsen er trykket ned, får begge udgange maksimal lysstyrke
      analogWrite(outputTailBrakeLight, maxBrightness);
      analogWrite(outputBrakeOnlyLight, maxBrightness);
    } else {
      // Hvis kun baglys er tændt - reducer lysstyrken
      analogWrite(outputTailBrakeLight, tailLightDimmed);
      analogWrite(outputBrakeOnlyLight, 0);
    }
  } else {
    // Sluk LED'er hvis der ikke er noget signal
    analogWrite(outputTailBrakeLight, 0);
    analogWrite(outputBrakeOnlyLight, 0);
  }

  // ========== Logik for katastrofeblink ==========
  // Hvis begge blinklys er aktive - aktivér hazard tilstand
  if (leftActive && rightActive) {
    if (currentMillis - previousMillisHazard >= blinkInterval) {
      previousMillisHazard = currentMillis;
      hazardBlinkState = !hazardBlinkState;
    }
