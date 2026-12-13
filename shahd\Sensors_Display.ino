long getDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return 999;

  return (duration * 0.034) / 2;
}

void showOccupied(long dist) {
  lcd.setCursor(0, 0);
  lcd.print("ROOM OCCUPIED   ");
  lcd.setCursor(0, 1);
  lcd.print("Dist: ");
  lcd.print(dist);
  lcd.print(" cm      ");
}

void showCountdown(long sec) {
  lcd.setCursor(0, 0);
  lcd.print("NO MOTION - WAIT");
  lcd.setCursor(0, 1);
  lcd.print("Off in: ");
  lcd.print(sec);
  lcd.print(" sec    ");
}

void showEmpty() {
  lcd.setCursor(0, 0);
  lcd.print("Status:         ");
  lcd.setCursor(0, 1);
  lcd.print("ROOM EMPTY      ");
}
