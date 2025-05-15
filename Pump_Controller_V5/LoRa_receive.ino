void receiveData() {

  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String receivedBuffer = "";
    while (LoRa.available()) {
      receivedBuffer += (char)LoRa.read();
    }

    Serial.print(F("From gateWay receivedBuffer: "));
    Serial.println(receivedBuffer);

    StaticJsonDocument<200> receiveJsonObj;
    DeserializationError error = deserializeJson(receiveJsonObj, receivedBuffer);

    if (!error) {
      receivedTimer = receiveJsonObj["Timer"];
      command = receiveJsonObj["command"];

      if (command /*== "On"*/ && (millis() / 1000) > nextOnInterval + motorNextOnTimeValue) {  // pump on
        pumpOn();
        pumpStartTime = millis() / 1000;
        motorNextOnTimeValue = MOTOR_OFF_TIME;
      }

      if (command /*== "Off"*/) {  // pump off
        pumpOff();
        sentData.pumpState = false;
        nextOnInterval = millis() / 1000;  // start off timer
      }

      // while (condition) {
      delay(10);
      StaticJsonDocument<200> ackjsonObj;
      if (sentData.pumpState)
        ackjsonObj["ACK"] = "On";
      else ackjsonObj["ACK"] = "Off";

      String ackjsonPac;
      serializeJson(ackjsonObj, ackjsonPac);
      LoRa.beginPacket();
      LoRa.print(ackjsonPac);
      LoRa.endPacket();
      // }






      Serial.print(F("Timer: "));
      Serial.println(receivedTimer);
      Serial.print(F("command: "));
      Serial.println(command);

    } else {
      Serial.println(F("JSON Parse Error!"));
    }
  }
}
