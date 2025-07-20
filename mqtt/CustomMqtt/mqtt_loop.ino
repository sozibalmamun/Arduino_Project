void mqtt_callback(char* topic, uint8_t* payload, unsigned int length) {
  Serial.print("Message arrived: ");
  Serial.print(topic);
  Serial.print("  ");
  String msg = "";
  for (int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  Serial.println(msg);
}
bool mqtt_read_byte(WiFiClient* client, uint8_t* byte) {
  if (client->available()) {
    *byte = client->read();
    return true;
  }
  return false;
}

uint16_t mqtt_read_packet(WiFiClient* client, uint8_t* buffer, size_t bufferSize, uint8_t* lengthLength) {
  uint16_t len = 0;
  uint8_t byte;

  if (!mqtt_read_byte(client, &byte)) return 0;
  buffer[len++] = byte;

  bool isPublish = (buffer[0] & 0xF0) == MQTTPUBLISH;
  uint32_t multiplier = 1;
  uint32_t length = 0;
  uint8_t digit = 0;
  uint16_t skip = 0;
  uint32_t start = 0;

  // Read remaining length
  do {
    if (len >= 5) {
      printf("MQTT: Invalid remaining length encoding\n");
      client->stop();
      return 0;
    }
    if (!mqtt_read_byte(client, &digit)) return 0;
    buffer[len++] = digit;
    length += (digit & 127) * multiplier;
    multiplier *= 128;
  } while ((digit & 128) != 0);

  *lengthLength = len - 1;

  // Calculate skip if publish
  if (isPublish) {
    if (!mqtt_read_byte(client, &byte)) return 0;
    buffer[len++] = byte;
    if (!mqtt_read_byte(client, &byte)) return 0;
    buffer[len++] = byte;
    skip = (buffer[*lengthLength + 1] << 8) + buffer[*lengthLength + 2];
    start = 2;
    if (buffer[0] & MQTTQOS1) skip += 2;
  }

  uint32_t idx = len;
  for (uint32_t i = start; i < length; i++) {
    if (!mqtt_read_byte(client, &digit)) return 0;
    if (len < bufferSize) buffer[len++] = digit;
    idx++;
  }

  if (idx > bufferSize) {
    printf("MQTT: Buffer too small, dropping packet\n");
    return 0;
  }

  return len;
}
bool isconnected() {
  bool rc;
  if (client == NULL) {
    Serial.println("client null");
    rc = false;
  } else {
    rc = (int)client.connected();
    if (!rc) {
      client.flush();
      client.stop();
    }
  }
  return rc;
}

bool mqtt_custom_loop(WiFiClient* client, uint8_t* buffer, size_t bufferSize,
                      unsigned long& lastInActivity, unsigned long& lastOutActivity,
                      bool& pingOutstanding, uint16_t keepAlive,
                      void (*mqtt_callback)(char*, uint8_t*, unsigned int)) {

  unsigned long t = millis();

  // Handle keep-alive
  if ((t - lastInActivity > keepAlive * 1000UL) || (t - lastOutActivity > keepAlive * 1000UL)) {
    if (pingOutstanding) {
      printf("MQTT: Ping timeout\n");
      client->flush();
      client->stop();
      return false;
    } else {
      // Send ping request
      buffer[0] = MQTTPINGREQ;
      buffer[1] = 0;
      client->write(buffer, 2);
      printf("MQTT: Sent PINGREQ\n");

      lastOutActivity = t;
      lastInActivity = t;
      pingOutstanding = true;
    }
  }

  if (client->available()) {
    uint8_t llen = 0;
    uint16_t len = mqtt_read_packet(client, buffer, bufferSize, &llen);
    if (len == 0) {
      if (!client->connected()) return false;
      return true;
    }

    lastInActivity = t;
    uint8_t type = buffer[0] & 0xF0;

    if (type == MQTTPUBLISH) {
      uint16_t topicLen = (buffer[llen + 1] << 8) + buffer[llen + 2];
      memmove(buffer + llen + 2, buffer + llen + 3, topicLen);  // Shift topic forward
      buffer[llen + 2 + topicLen] = 0;                          // NULL terminate topic

      char* topic = (char*)(buffer + llen + 2);
      uint8_t* payload = nullptr;

      if ((buffer[0] & 0x06) == MQTTQOS1) {
        uint16_t msgId = (buffer[llen + 3 + topicLen] << 8) + buffer[llen + 4 + topicLen];
        payload = buffer + llen + 5 + topicLen;

        if (mqtt_callback) {
          mqtt_callback(topic, payload, len - llen - 5 - topicLen);
        }
        // Send PUBACK
        buffer[0] = MQTTPUBACK;
        buffer[1] = 2;
        buffer[2] = msgId >> 8;
        buffer[3] = msgId & 0xFF;
        client->write(buffer, 4);
        lastOutActivity = t;
        printf("MQTT: Sent PUBACK for msgId=%u\n", msgId);
      } else {
        payload = buffer + llen + 3 + topicLen;
        if (mqtt_callback) {
          mqtt_callback(topic, payload, len - llen - 3 - topicLen);
        }
      }

    } else if (type == MQTTPINGREQ) {
      buffer[0] = MQTTPINGRESP;
      buffer[1] = 0;
      client->write(buffer, 2);
      printf("MQTT: Received PINGREQ, sent PINGRESP\n");

    } else if (type == MQTTPINGRESP) {
      pingOutstanding = false;
      printf("MQTT: Received PINGRESP\n");
    }
  }

  return true;
}


bool mqtt_custom_connect(WiFiClient* client, uint8_t* buffer, size_t bufferSize,
                         const char* client_id, const char* username, const char* password,
                         bool cleanSession, uint16_t keepAlive) {
  if (!client->connected()) {
    Serial.println("[MQTT] Client not connected to broker");
    return false;
  }

  // --- MQTT CONNECT packet fixed header ---
  size_t index = 0;
  buffer[index++] = 0x10;  // MQTT CONNECT packet type (0x10)

  // --- Start building variable header + payload into a temp buffer ---
  uint8_t varPayload[bufferSize - 2];  // temp to build message body
  size_t vindex = 0;

  // --- Variable Header ---
  // Protocol Name "MQTT"
  varPayload[vindex++] = 0x00;
  varPayload[vindex++] = 0x04;
  varPayload[vindex++] = 'M';
  varPayload[vindex++] = 'Q';
  varPayload[vindex++] = 'T';
  varPayload[vindex++] = 'T';

  // Protocol Level 4 = MQTT 3.1.1
  varPayload[vindex++] = 0x04;

  // Connect Flags
  uint8_t connectFlags = 0;
  if (cleanSession) connectFlags |= 0x02;
  if (username) connectFlags |= 0x80;
  if (password) connectFlags |= 0x40;
  varPayload[vindex++] = connectFlags;

  // Keep Alive
  varPayload[vindex++] = (keepAlive >> 8);
  varPayload[vindex++] = (keepAlive & 0xFF);

  // --- Payload ---
  // Client ID
  uint16_t client_id_len = strlen(client_id);
  varPayload[vindex++] = (client_id_len >> 8);
  varPayload[vindex++] = (client_id_len & 0xFF);
  memcpy(&varPayload[vindex], client_id, client_id_len);
  vindex += client_id_len;

  // Username
  if (username) {
    uint16_t user_len = strlen(username);
    varPayload[vindex++] = (user_len >> 8);
    varPayload[vindex++] = (user_len & 0xFF);
    memcpy(&varPayload[vindex], username, user_len);
    vindex += user_len;
  }

  // Password
  if (password) {
    uint16_t pass_len = strlen(password);
    varPayload[vindex++] = (pass_len >> 8);
    varPayload[vindex++] = (pass_len & 0xFF);
    memcpy(&varPayload[vindex], password, pass_len);
    vindex += pass_len;
  }

  // --- Remaining Length Encoding ---
  size_t remLen = vindex;
  size_t remIdx = 0;
  do {
    uint8_t encodedByte = remLen % 128;
    remLen /= 128;
    if (remLen > 0) {
      encodedByte |= 128;
    }
    buffer[index++] = encodedByte;
  } while (remLen > 0);

  // --- Append variable header + payload to main buffer ---
  memcpy(&buffer[index], varPayload, vindex);
  index += vindex;

  // --- Send to broker ---
  size_t sent = client->write(buffer, index);
  if (sent != index) {
    Serial.printf("[MQTT] Failed to send CONNECT packet (%d/%d bytes)\n", sent, index);
    return false;
  }

  Serial.println("[MQTT] CONNECT packet sent, waiting for CONNACK...");

  // --- Wait for CONNACK ---
  unsigned long start = millis();
  while (millis() - start < 5000) {
    if (client->available()) {
      uint8_t resp[4];
      if (client->read(resp, 4) == 4 && resp[0] == 0x20 && resp[1] == 0x02) {
        if (resp[3] == 0x00) {
          Serial.println("[MQTT] Connected successfully (CONNACK OK)");
          return true;
        } else {
          Serial.printf("[MQTT] CONNACK returned error code: %d\n", resp[3]);
          return false;
        }
      }
    }
  }

  Serial.println("[MQTT] Timeout waiting for CONNACK");
  return false;
}

int mqtt_connect_packet(uint8_t* buf, const char* client_id, const char* username, const char* password) {
  int i = 0;
  buf[i++] = 0x10;
  buf[i++] = 0;

  buf[i++] = 0x00;
  buf[i++] = 0x04;
  memcpy(&buf[i], "MQTT", 4);
  i += 4;
  buf[i++] = 0x04;
  buf[i++] = 0xC2;
  buf[i++] = 0x00;
  buf[i++] = MQTT_CONN_KEEPALIVE;

  uint16_t len = strlen(client_id);
  buf[i++] = len >> 8;
  buf[i++] = len & 0xFF;
  memcpy(&buf[i], client_id, len);
  i += len;

  len = strlen(username);
  buf[i++] = len >> 8;
  buf[i++] = len & 0xFF;
  memcpy(&buf[i], username, len);
  i += len;

  len = strlen(password);
  buf[i++] = len >> 8;
  buf[i++] = len & 0xFF;
  memcpy(&buf[i], password, len);
  i += len;

  buf[1] = i - 2;
  return i;
}