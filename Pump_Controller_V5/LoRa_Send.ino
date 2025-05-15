void sendData() {

  StaticJsonDocument<200> payloadJsonObj;

  Serial.println(F("Send to gateWay.."));

  if (sentData.manualState) {
    payloadJsonObj["pump_state"] = sentData.manualState;
    payloadJsonObj["manualstart"] = sentData.manualStart;
  } else {
    payloadJsonObj["pump_state"] = sentData.pumpState;
    payloadJsonObj["restartTimer"] = sentData.pumpResetTimeInterval;
  }
  payloadJsonObj["runningTime"] = sentData.pumpRunningTimeInterval;

  String jsonString;
  serializeJson(payloadJsonObj, jsonString);

  LoRa.beginPacket();
  LoRa.print(jsonString);
  LoRa.endPacket();

  if (LoRa.endPacket() == 1) {
    Serial.println(F("LoRa send success"));
  } else {
    Serial.println(F("LoRa send fail"));
  }
}
