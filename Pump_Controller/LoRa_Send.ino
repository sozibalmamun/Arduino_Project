void sendData() {

  Serial.println("Sending to gateWay..");

  if (sentData.manualState) {// manual state

    jsonDoc["pump_state"] = sentData.manualState;
    jsonDoc["manualstart"] = sentData.manualStart;
    jsonDoc["runningTime"] = sentData.pumpRunningTimeInterval;

  } else {

    jsonDoc["restartTimer"] = sentData.pumpResetTimeInterval;
    jsonDoc["runningTime"] = sentData.pumpRunningTimeInterval;
    jsonDoc["pump_state"] = sentData.pumpState;


  }

  String jsonString;
  serializeJson(jsonDoc, jsonString);

  LoRa.beginPacket();
  LoRa.print(jsonString);
  if (LoRa.endPacket() == 1) {
    Serial.print("Lora Pac : Manual State: ");
    Serial.print(sentData.manualState);
    Serial.print("|| Manual Start: ");
    Serial.print(sentData.manualStart);
    Serial.print("|| pump State: ");
    Serial.print((bool)jsonDoc["pump_state"]);
    Serial.print("|| restartTimer: ");
    Serial.print((uint32_t)jsonDoc["restartTimer"]);
    Serial.print("|| runningTime: ");
    Serial.println((uint32_t)jsonDoc["runningTime"]);

  } else {
    Serial.println("LoRa send fail");
  }

  jsonDoc.clear();  // Reuse the same memory

}
