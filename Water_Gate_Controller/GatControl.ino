
CommandType getCommandType(const char *cmd) {
  if (strcmp(cmd, "OPEN1") == 0) return CMD_OPEN1;
  if (strcmp(cmd, "CLOSE1") == 0) return CMD_CLOSE1;
  if (strcmp(cmd, "OPEN2") == 0) return CMD_OPEN2;
  if (strcmp(cmd, "CLOSE2") == 0) return CMD_CLOSE2;
  if (strcmp(cmd, "OPEN3") == 0) return CMD_OPEN3;
  if (strcmp(cmd, "CLOSE3") == 0) return CMD_CLOSE3;
  if (strcmp(cmd, "OPEN4") == 0) return CMD_OPEN4;
  if (strcmp(cmd, "CLOSE4") == 0) return CMD_CLOSE4;
  return CMD_NONE;
}

void startOpenGate(GateControl &gate) {
  digitalWrite(gate.pinA, HIGH);
  digitalWrite(gate.pinB, LOW);
  gate.isActive = true;
  gate.startTime = millis();
  
}

void startCloseGate(GateControl &gate) {
  digitalWrite(gate.pinA, LOW);
  digitalWrite(gate.pinB, HIGH);
  gate.isActive = true;
  gate.startTime = millis();
}
void updateGate(GateControl &gate) {
  if (gate.isActive && millis() - gate.startTime >= OPENING_TIME) {
    digitalWrite(gate.pinA, LOW);
    digitalWrite(gate.pinB, LOW);
    gate.isActive = false;
    Serial.println(gate.isOpening ? "Gate opened" : "Gate closed");
  }
}

// void openGate(int pinA, int pinB) {
//   digitalWrite(pinA, HIGH);
//   digitalWrite(pinB, LOW);
//   delay(12000);
//   digitalWrite(pinA, LOW);
//   digitalWrite(pinB, LOW);
// }

// void closeGate(int pinA, int pinB) {
//   digitalWrite(pinA, LOW);
//   digitalWrite(pinB, HIGH);
//   delay(12000);
//   digitalWrite(pinA, LOW);
//   digitalWrite(pinB, LOW);
// }