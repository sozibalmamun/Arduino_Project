void receiveData(void) {
  int packetSize = LoRa.parsePacket();
  if (packetSize > 0) {

    char receivedBuffer[500];
    memset(receivedBuffer, 0, sizeof(receivedBuffer));
    uint16_t index = 0;
    while (LoRa.available() && index < sizeof(receivedBuffer) - 1) {
      receivedBuffer[index++] = (char)LoRa.read();
    }
    receivedBuffer[index] = '\0';

    Serial.print("From gateWay receivedBuffer: ");
    Serial.println(receivedBuffer);

    DeserializationError error = deserializeJson(jsonDoc, receivedBuffer);

    if (error) {
      Serial.println("JSON Parse Error!");
      jsonDoc.clear();  // Reuse the same memory

      return;
    } else {
      receivedTimer = jsonDoc["Timer"];
      command = jsonDoc["command"];

      if (command && (millis() / 1000) > nextOnInterval + motorNextOnTimeValue) {
        pumpOn();
        pumpStartTime = millis() / 1000;
        motorNextOnTimeValue = MOTOR_OFF_RESET_TIME;
      }

      if (command) {
        pumpOff();
        sentData.pumpState = false;
        nextOnInterval = millis() / 1000;
      }
      // Reuse jsonDoc for ACK
      jsonDoc.clear();  // Reuse the same memory
      delay(10);
      if (sentData.pumpState)
        jsonDoc["ACK"] = "On";
      else
        jsonDoc["ACK"] = "Off";

      String ackjsonPac;
      serializeJson(jsonDoc, ackjsonPac);
      LoRa.beginPacket();
      LoRa.print(ackjsonPac);
      LoRa.endPacket();

      Serial.print("Timer: ");
      Serial.println(receivedTimer);
      Serial.print("command: ");
      Serial.println(command);
      jsonDoc.clear();  // Reuse the same memory


    }
  }
}
