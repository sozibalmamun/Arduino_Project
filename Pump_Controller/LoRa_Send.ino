void sendData() {

  Serial.println("Sending to gateWay..");

  if (sentData.manualState) {
    jsonDoc["pump_state"] = sentData.manualState;
    jsonDoc["manualstart"] = sentData.manualStart;
  } else {
    jsonDoc["restartTimer"] = sentData.pumpResetTimeInterval;
  }
  jsonDoc["pump_state"] = sentData.pumpState;
  jsonDoc["runningTime"] = sentData.pumpRunningTimeInterval;

  String jsonString;
  serializeJson(jsonDoc, jsonString);
  jsonDoc.clear();  // Reuse the same memory

  LoRa.beginPacket();
  LoRa.print(jsonString);
  if (LoRa.endPacket() == 1) {
    Serial.print("Lora Pac : Manual State: ");
    Serial.print(sentData.manualState);
    Serial.print("|| Manual Start: ");
    Serial.print(sentData.manualState);
    Serial.print("|| pump State: ");
    Serial.print(sentData.pumpState);
    Serial.print("|| restartTimer: ");
    Serial.print(sentData.pumpResetTimeInterval);
    Serial.print("|| runningTime: ");
    Serial.println(sentData.pumpRunningTimeInterval);

  } else {
    Serial.println("LoRa send fail");
  }
}
