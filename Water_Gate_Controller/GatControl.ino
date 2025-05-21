CommandType getCommandType(const char *cmd) {


#if defined(DEBUG)
  char *newline = strchr(cmd, '\n');
  if (newline) *newline = '\0';
  newline = strchr(cmd, '\r');
  if (newline) *newline = '\0';
#endif

  if (strcmp(cmd, "OPEN1") == 0) {
    LoRa.beginPacket();
    LoRa.print("GC1OPEN1");
    if (LoRa.endPacket() == 1) return CMD_OPEN1;
    else return CMD_NONE;
  }

  if (strcmp(cmd, "CLOSE1") == 0) {
    LoRa.beginPacket();
    LoRa.print("GC1CLOSE1");
    if (LoRa.endPacket() == 1) return CMD_CLOSE1;
    else return CMD_NONE;
  }

  if (strcmp(cmd, "OPEN2") == 0) {
    LoRa.beginPacket();
    LoRa.print("GC1OPEN2");
    if (LoRa.endPacket() == 1) return CMD_OPEN2;
    else return CMD_NONE;
  }

  if (strcmp(cmd, "CLOSE2") == 0) {
    LoRa.beginPacket();
    LoRa.print("GC1CLOSE2");
    if (LoRa.endPacket() == 1) return CMD_CLOSE2;
    else return CMD_NONE;
  }

  if (strcmp(cmd, "OPEN3") == 0) {
    LoRa.beginPacket();
    LoRa.print("GC1OPEN3");
    if (LoRa.endPacket() == 1) return CMD_OPEN3;
    else return CMD_NONE;
  }

  if (strcmp(cmd, "CLOSE3") == 0) {
    LoRa.beginPacket();
    LoRa.print("GC1CLOSE3");
    if (LoRa.endPacket() == 1) return CMD_CLOSE3;
    else return CMD_NONE;
  }

  if (strcmp(cmd, "OPEN4") == 0) {
    LoRa.beginPacket();
    LoRa.print("GC1OPEN4");

    if (LoRa.endPacket() == 1) return CMD_OPEN4;
    else return CMD_NONE;
  }

  if (strcmp(cmd, "CLOSE4") == 0) {
    LoRa.beginPacket();
    LoRa.print("GC1CLOSE4");
    if (LoRa.endPacket() == 1) return CMD_CLOSE4;
    else return CMD_NONE;
  }
  return CMD_NONE;
}

void startOpenGate(GateControl &gate) {
  digitalWrite(gate.pinA, HIGH);
  digitalWrite(gate.pinB, LOW);
  gate.isActive = 1;
  gate.isRuning = 1;
  gate.startTime = millis();
  Serial.println("Gate Opening");

}

void startCloseGate(GateControl &gate) {
  digitalWrite(gate.pinA, LOW);
  digitalWrite(gate.pinB, HIGH);
  gate.isRuning = 1;
  gate.isActive = 0;
  gate.startTime = millis();
  Serial.println("Gate Closing");

}
void updateGate(GateControl &gate) {
  if (gate.isRuning  &&  millis() - gate.startTime >= OPENING_TIME) {
    digitalWrite(gate.pinA, LOW);
    digitalWrite(gate.pinB, LOW);
    gate.isRuning = 0;

    Serial.print("Gate ");
    Serial.println(gate.isActive ? "Opened"
                   : "Closed");
  }
}
