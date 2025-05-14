void receiveData() {

  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String received = "";
    while (LoRa.available()) {
      received += (char)LoRa.read();
    }

    Serial.print(F("From gateWay Received: "));
    Serial.println(received);

    StaticJsonDocument<200> doc;
    DeserializationError error = deserializeJson(doc, received);

    if (!error) {

      receivedTimer = doc["Timer"];
      command = doc["command"];

      if (command && (millis() / 1000) > nextOnInterval + motorNextOnTimeValue) {  // pump on

        pumpOn();
        pumpStartTime = millis() / 1000;
        motorNextOnTimeValue = MOTOR_OFF_TIME;
      }

      if (!command) {  // pump off
        pumpOff();
        sentData.pumpState = false;
        nextOnInterval = millis() / 1000;  // start off timer
      }

      Serial.print(F("Timer: "));
      Serial.println(receivedTimer);
      Serial.print(F("command: "));
      Serial.println(command);

    } else {
      Serial.println(F("JSON Parse Error!"));
    }
  }
}
