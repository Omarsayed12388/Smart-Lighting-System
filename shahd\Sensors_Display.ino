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
