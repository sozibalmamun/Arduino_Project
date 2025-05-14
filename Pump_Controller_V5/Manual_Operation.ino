


void Manual()
{
  if(!digitalRead(DetectRelay))
  {
    manual_start = "On";
    manual_state = true;
    StaticJsonDocument<200> doc;
   
    doc["pump_state"] = manual_state ;
    doc["manualstart"] = manual_start;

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
    }

    else {
     
      manual_start = "";
    }

}