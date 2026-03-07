void webSocketEvent( WStype_t  type, uint8_t * payload, const size_t& length)
{
  switch (type)
  {
    case WStype_DISCONNECTED:
      if (alreadyConnected)
      {
        Serial.println("[WSc] Disconnected!");
        alreadyConnected = false;
      }

      break;

    case WStype_CONNECTED:
    {
      alreadyConnected = true;

      Serial.print("[WSc] Connected to url: ");
      Serial.println((char *) payload);

      // send message to server when Connected
      webSocket.sendTXT("Connected");
    }
    break;

    case WStype_TEXT:
      Serial.print("[WSc] get text: ");
      Serial.println((char *) payload);

      // send message to server
      // webSocket.sendTXT("message here");
      break;

    case WStype_BIN:
      Serial.print("[WSc] get binary length: ");
      Serial.println(length);

      // KH, To check
      // hexdump(payload, length);

      // send data to server
      webSocket.sendBIN(payload, length);
      break;

    case WStype_PING:
      // pong will be send automatically
      Serial.println("[WSc] get ping");
      break;

    case WStype_PONG:
      // answer to a ping we send
      Serial.println("[WSc] get pong");
      break;

    default:
      break;
  }
}

void TCPReadTask(void *parameter) {
  while (1) {
    // Wait indefinitely for notification
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

    // Notification received → read TCP
    if (wifiClient.connected()) {
      while (wifiClient.available()) {
        String data = wifiClient.readStringUntil('\n');
        Serial.println("TCP RX: " + data);
        // queu here
      }
    }
  }
}
void WiFiTask(void *parameter) {

  const char *ssid = "myssid";
  const char *password = "mypassword";

  while (1) {
    // Check WiFi connection
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("Connecting to WiFi...");
      WiFi.begin(ssid, password);

      int retry = 0;
      while (WiFi.status() != WL_CONNECTED && retry < 20) {
        vTaskDelay(pdMS_TO_TICKS(500));
        Serial.print(".");
        retry++;
      }

      wifiConnected = (WiFi.status() == WL_CONNECTED);
      if (wifiConnected) {
        Serial.println("\nWiFi connected!");
      } else {
        Serial.println("\nWiFi failed, will fallback to GSM");
      }
    } else {
      wifiConnected = true;
    }

    // Maintain TCP over WiFi
    if (wifiConnected) {

      if (!tcpConnected || !wifiClient.connected()) {
        Serial.println("Connecting TCP over WiFi...");
        if (wifiClient.connect(tcpHost, tcpPort)) {
          Serial.println("TCP connected via WiFi!");
          tcpConnected = true;
        } else {
          Serial.println("WiFi TCP connect failed.");
          tcpConnected = false;
        }
      } else {
        // Notify TCPReadTask that data may be available
        if (tcpReadTaskHandle != NULL) {
          xTaskNotifyGive(tcpReadTaskHandle);
        }
      }

    } else {
      tcpConnected = false;  // WiFi not available
    }
    vTaskDelay(pdMS_TO_TICKS(200));
  }
}

// ----------------- GSM TASK -----------------
void GSMTask(void *parameter) {
  while (1) {
    if (!wifiConnected) {  // Only fallback if WiFi down
      if (xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE) {
        if (gsmReady_flag) {
          if (!gsmConnected) {
            Serial.println("GSM TCP disconnected, reconnecting...");
            gsmConnected = connectTCP(tcpHost, tcpPort);
            if (gsmConnected) Serial.println("GSM TCP connected!");
          } else {
            gsmConnected = true;
            // Check available TCP data via AT+CIPRXGET=4
            char rxBuffer[512];
            if (readTCPPayload("AT+CIPRXGET=4",
                               "+CIPRXGET: 4,",
                               rxBuffer,
                               sizeof(rxBuffer),
                               2000)) {
              // Parse length
              int available_bytes = atoi(rxBuffer + strlen("+CIPRXGET: 4,"));
              if (available_bytes > 0) {
                char cmd[32];
                sprintf(cmd, "AT+CIPRXGET=2,%d", available_bytes);
                readTCPPayload(cmd, "OK", rxBuffer, sizeof(rxBuffer), 3000);
                Serial.println(F("Payload Received:"));
                Serial.println(rxBuffer);
                // queu here
              }
            }
          }
        }
        xSemaphoreGive(xMutex);
      }
    } else {
      gsmConnected = false;  // WiFi available → GSM idle
    }

    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void checkSMSCall(void *parameter) {
  while (1) {
    if (!alarm_on && !pair_mode && gsmReady_flag) {

      // Take mutex before working
      if (xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE) {
        checkSMSToConfigure();  // critical section
        if (!device_not_ready) {
          check_for_call();
        }
        gsmConnected = isConnected();
        xSemaphoreGive(xMutex);  // release mutex
      }
    }
    vTaskDelay(200 / portTICK_PERIOD_MS);
  }
}

bool isConnected() {
  if (!sendATcommand("AT+CIPSTATUS", "OK", 1000))
    return false;
  if (!sendATcommand("", "STATE: CONNECT OK", 2000))
    return false;
  return true;
}

bool connectTCP(const char* host, int port) {
  char cmd[128];

  // Disable SSL
  if (!sendATcommand("AT+CIPSSL=0", "OK", 5000)) {
    ESP_LOGE("SIM", "Failed to disable SSL");
    return false;
  }
  // Close any existing TCP connection
  if (!sendATcommand("AT+CIPSHUT", "SHUT OK", 3000)) {
    ESP_LOGW("SIM", "CIPSHUT failed, retrying...");
    vTaskDelay(pdMS_TO_TICKS(1000));  // Wait a bit
    if (!sendATcommand("AT+CIPSHUT", "SHUT OK", 3000)) {
      ESP_LOGE("SIM", "CIPSHUT failed after retry");
      return false;
    }
  }
  //  Optional - check current IP status (not mandatory but useful)
  sendATcommand("AT+CIPSTATUS", "STATE", 1000);

  //  Set to single connection mode
  if (!sendATcommand("AT+CIPMUX=0", "OK", 1000)) {
    ESP_LOGE("SIM", "Failed to set CIPMUX");
    return false;
  }

  // Enable manual read mode for TCP
  if (!sendATcommand("AT+CIPRXGET=1", "OK", 1000)) {
    ESP_LOGE("SIM", "Failed to enable manual TCP read");
    return false;
  }

  // Start the TCP connection
  // snprintf(cmd, sizeof(cmd), "AT+CIPSTART=\"TCP\",\"%s\",\"%d\"", host, port);
  snprintf(cmd, sizeof(cmd), "AT+CIPSTART=\"TCP\",\"%s\",\"%d\"", host, port);
  if (!sendATcommand(cmd, "CONNECT OK", 8000)) {
    ESP_LOGE("SIM", "TCP Connect failed");
    return false;
  }

  ESP_LOGI("SIM", "TCP connection established successfully");
  return true;
}
bool readTCPPayload(const char* ATcommand,
                    const char* expected_answer,
                    char* response,
                    size_t response_size,
                    uint32_t timeout) {
  uint16_t index = 0;
  uint32_t start = millis();

  memset(response, 0, response_size);

  // Clear UART buffer
  while (gsmSerial.available())
    gsmSerial.read();

  gsmSerial.println(ATcommand);

  while ((millis() - start) < timeout) {
    while (gsmSerial.available()) {
      char c = gsmSerial.read();

      if (index < response_size - 1)  // prevent overflow
      {
        response[index++] = c;
        response[index] = '\0';  // keep string terminated
      }

      Serial.print(c);

      // Check expected answer
      if (strstr(response, expected_answer) != NULL) {
        return true;
      }
    }
    vTaskDelay(pdMS_TO_TICKS(10));
  }

  return false;  // timeout
}

