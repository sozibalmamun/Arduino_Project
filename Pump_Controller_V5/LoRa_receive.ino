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

      received_Timer = doc["Timer"];
      command = doc["command"];

      if (command && received_Timer > 0 && (millis() / 1000) > nextOnInterval + MOTOR_OFF_TIME) {  // pump on
        pumpOn();
        pumpStartTime = millis() / 1000;
      }

      if (command) {  // pump off
        pumpOff();
        sentData.pumpState = false;
        nextOnInterval = millis() / 1000;  // start timer
      }

      Serial.print(F("Timer: "));
      Serial.println(received_Timer);
      Serial.print(F("command: "));
      Serial.println(command);

    } else {
      Serial.println(F("JSON Parse Error!"));
    }
  }
}
