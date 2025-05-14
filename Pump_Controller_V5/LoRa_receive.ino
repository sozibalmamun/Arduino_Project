


void receiveData() {

  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String received = "";
    while (LoRa.available()) {
      received += (char)LoRa.read();
    }
    Serial.println("receive from server..................... ");
    Serial.print("Received: ");
    Serial.println(received);

    if ("ON") { // pump on
      pumpOn();
    }












    //    StaticJsonDocument<200> doc;
    //    DeserializationError error = deserializeJson(doc, received);
    //
    //    if (!error) {
    //
    //      command = doc["command"];
    //      // received_Timer = doc["Timer"];
    //
    //    }
  }
}
