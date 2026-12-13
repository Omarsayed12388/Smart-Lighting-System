void loop() {
  long distance = getDistanceCm();
  bool presenceDetected = (distance >= 5 && distance <= DISTANCE_THRESHOLD_CM);

  if (presenceDetected) {
    handlePresence(distance);
  } else if (roomOccupied) {
    handleCountdown();
  }

  delay(60);
}

void handlePresence(long distance) {
  lastPresenceTime = millis();

  if (!roomOccupied) {
    roomOccupied = true;
    digitalWrite(RELAY_PIN, RELAY_ON);
  }

  if (inCountdown || (millis() - lastLcdUpdate >= 300)) {
    inCountdown = false;
    lastDisplayedSec = -1;
    lastLcdUpdate = millis();
    showOccupied(distance);
  }
}
