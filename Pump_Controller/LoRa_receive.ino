void receiveData(void) {

#if defined(DEBUG)
  debug = false;
#endif

  int packetSize = LoRa.parsePacket();

#if defined(DEBUG)
  packetSize = 10;
#endif

  if (packetSize > 0) {

    char receivedBuffer[256];
    memset(receivedBuffer, 0, sizeof(receivedBuffer));
    uint16_t index = 0;
    while (LoRa.available() && index < sizeof(receivedBuffer) - 1) {
      receivedBuffer[index++] = (char)LoRa.read();
    }
    receivedBuffer[index] = '\0';

    Serial.print("From gateWay receivedBuffer: ");

#if defined(DEBUG)
    String jsonPacket = "{\"Timer\":60,\"command\":\"On\"}";
    DeserializationError error = deserializeJson(jsonDoc, jsonPacket);
#else
    Serial.println(receivedBuffer);
    DeserializationError error = deserializeJson(jsonDoc, receivedBuffer);
#endif

    if (error) {
      Serial.println("JSON Parse Error!");
      jsonDoc.clear();  // Reuse the same memory

      return;
    } else {
      receivedTimer = jsonDoc["Timer"];
      command = jsonDoc["command"];

      Serial.print("Timer: ");
      Serial.println(receivedTimer);
      Serial.print("command: ");
      Serial.println(command);

      if (strcmp(command, "On") == 0 && (millis() / 1000) > nextOnInterval + motorNextOnTimeValue) {
        pumpOn();
        pumpStartTime = millis() / 1000;
        
#if defined(DEBUG)
        Serial.print("PumpStartTime... ");    Serial.println(pumpStartTime);
#endif

        motorNextOnTimeValue = MOTOR_OFF_RESET_TIME;
      }

      if (strcmp(command, "Off") == 0) {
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
      jsonDoc.clear();  // Reuse the same memory


    }
  }
}
