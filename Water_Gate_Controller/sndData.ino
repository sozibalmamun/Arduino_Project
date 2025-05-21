bool sendData() {

  jsonDoc["node"] = "GC1";
  jsonDoc["G1"] = gate1.isActive;
  jsonDoc["G2"] = gate2.isActive;
  jsonDoc["G3"] = gate3.isActive;
  jsonDoc["G4"] = gate4.isActive;
#if defined(PIR)
  jsonDoc["pir"] = motionDetected;
#endif
  jsonDoc["bat"] = analogRead(Battery);  // Battery ADC reading


  String jsonString;
  serializeJson(jsonDoc, jsonString);

  //  Print before clearing
  Serial.print("Sending JSON: ");
  Serial.println(jsonString);

  jsonDoc.clear();

  LoRa.beginPacket();
  LoRa.print(jsonString);
  if (LoRa.endPacket() == 1)
    return true;
  else
    return false;  //  was missing 'return' here
}
