void handleCountdown() {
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
