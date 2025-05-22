bool receiveData() {

  if (
#if !defined(DEBUG)
    LoRa.parsePacket() > 0
#else
    Serial.available()
#endif
  ) {
    char receivedBuffer[50];
    memset(receivedBuffer, 0, sizeof(receivedBuffer));
    uint16_t index = 0;
    while (
#if !defined(DEBUG)
      LoRa.available()
#else
      Serial.available()
#endif
      && index < sizeof(receivedBuffer) - 1) {
      receivedBuffer[index++] =
#if !defined(DEBUG)
        (char)LoRa.read();
#else
        (char)Serial.read();
      delay(10);
#endif
    }
    receivedBuffer[index] = '\0';

    Serial.print("From gateway receivedBuffer: ");
    Serial.println(receivedBuffer);

    CommandType commandType = getCommandType(receivedBuffer);

    Serial.println("commandType " + commandType);
    switch (commandType) {
      case CMD_OPEN1: startOpenGate(gate1); break;
      case CMD_CLOSE1: startCloseGate(gate1); break;
      case CMD_OPEN2: startOpenGate(gate2); break;
      case CMD_CLOSE2: startCloseGate(gate2); break;
      case CMD_OPEN3: startOpenGate(gate3); break;
      case CMD_CLOSE3: startCloseGate(gate3); break;
      case CMD_OPEN4: startOpenGate(gate4); break;
      case CMD_CLOSE4: startCloseGate(gate4); break;
      default: Serial.println("Unknown command received!"); break;
    }
    return true;
  } else return false;
}
