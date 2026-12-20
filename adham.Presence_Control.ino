void loop() {
  long distance = getDistanceCm();
  bool presenceDetected = (distance >= 5 && distance <= DISTANCE_THRESHOLD_CM);

  if (presenceDetected) {
    lastPresenceTime = millis();
    if (!roomOccupied) {
      roomOccupied = true;
      digitalWrite(RELAY_PIN, RELAY_ON);
    }
    if (inCountdown || (millis() - lastLcdUpdate >= 300)) {
      inCountdown = false;-
      lastDisplayedSec = -1;
      lastLcdUpdate = millis();
      showOccupied(distance);
    }
  } else if (roomOccupied) {
    unsigned long elapsed = millis() - lastPresenceTime;
    if (elapsed >= TIMEOUT_MS) {
      roomOccupied = false;
      inCountdown = false;
      lastDisplayedSec = -1;
      digitalWrite(RELAY_PIN, RELAY_OFF);
      showEmpty();
    } else {
      inCountdown = true;
      long remainingSec = (TIMEOUT_MS - elapsed + 999) / 1000;
      if (remainingSec != lastDisplayedSec) {
        lastDisplayedSec = remainingSec;
        showCountdown(remainingSec);
      }
    }
  }

  delay(60);
}
