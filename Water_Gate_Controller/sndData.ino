bool sent(const char *cmd) {
  LoRa.beginPacket();
  LoRa.print(cmd);
  if (LoRa.endPacket() == 1) return true;
  else false;
}