

void sendData() {
  StaticJsonDocument<200> doc;

  doc["pump_state"] = isRelayOn;
 
  Serial.println("Send to server..................... "); 
  Serial.print("State: "); Serial.println(isRelayOn);
  
  String jsonString;
  serializeJson(doc, jsonString);
  
  
  LoRa.beginPacket();
  LoRa.print(jsonString);
  LoRa.endPacket();


  if (LoRa.endPacket() == 1) {
    Serial.println("LoRa send success");
    erase_timer = false;
  } else {
    Serial.println("LoRa send fail");
  }
  // delay(200);
}