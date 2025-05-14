

void sendData() {
  StaticJsonDocument<200> doc;

  Serial.println(F("Send to gateWay.."));

  if (sentData.manualState) {
    doc["pump_state"] = sentData.manualState;
    doc["manualstart"] = sentData.manualStart;
  } else {
    doc["pump_state"] = sentData.pumpState;
    doc["restartTimer"] = sentData.pumpResetTimeInterval;
  }
  doc["runningTime"] = sentData.pumpRunningTimeInterval;

  String jsonString;
  serializeJson(doc, jsonString);

  LoRa.beginPacket();
  LoRa.print(jsonString);
  LoRa.endPacket();

  if (LoRa.endPacket() == 1) {
    Serial.println(F("LoRa send success"));
  } else {
    Serial.println(F("LoRa send fail"));
  }
}
