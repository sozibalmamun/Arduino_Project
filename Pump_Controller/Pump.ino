void pumpOn(void) {
  Serial.println("pumpOn");

  digitalWrite(OnRelay, HIGH);
  delay(1000);
  digitalWrite(OnRelay, LOW);

  digitalWrite(OnLED, HIGH);
  digitalWrite(OffLED, LOW);
  digitalWrite(ForbidLED, LOW);

  sentData.pumpState = true;
}
void pumpOff(void) {
  Serial.println("pumpOff");
  command = "";
  digitalWrite(OffRelay, HIGH);
  delay(1000);
  digitalWrite(OffRelay, LOW);
  digitalWrite(OnLED, LOW);

  sentData.pumpState = false;
  sentData.pumpRunningTimeInterval = 0;  // reset timer
  pumpStartTime = 0;
}
