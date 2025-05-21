
void externalEvent(bool state) {
//  motionDetected = true;
#if defined(PIR)
  Serial.print("Pir ");
  Serial.println(state);
  if (!state) {
    motionDetected = state;
    digitalWrite(Buzzer, state);
    // init time here
    pirResetInterval = millis();
  }
#endif
  digitalWrite(LED, analogRead(LDR) >= LDR_THRESHOLD ? HIGH : LOW);
}
