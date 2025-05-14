


void pumpOn() {
  digitalWrite(OnRelay, HIGH);
  delay(1000);
  digitalWrite(OnRelay, LOW);

  digitalWrite(OnLED,HIGH);
  digitalWrite(OffLED, LOW);
  digitalWrite(ForbidLED, LOW);
  isRelayOn = true;
}


void pumpOff() {

  isRelayOn = false;

  digitalWrite(OffRelay, HIGH);
  delay(1000);
  digitalWrite(OffRelay, LOW);
  digitalWrite(OnLED,LOW);
  
}
