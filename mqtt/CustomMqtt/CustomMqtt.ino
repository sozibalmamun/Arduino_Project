#include <WiFi.h>
WiFiClient client;

#define MQTT_DISCONNECTED 0
#define MQTT_CONNECTION_TIMEOUT 1
#define MQTTPUBLISH 0x30
#define MQTTPUBACK 0x40
#define MQTTPINGREQ 0xC0
#define MQTTPINGRESP 0xD0
#define MQTTQOS1 0x02

#define MQTT_PROTOCOL_LEVEL 4

// MQTT control packet types
#define MQTT_CTRL_CONNECT 0x01
#define MQTT_CONN_USERNAMEFLAG 0x80
#define MQTT_CONN_PASSWORDFLAG 0x40
#define MQTT_CONN_CLEANSESSION 0x02
#define MQTT_CONN_KEEPALIVE 15  // Keep alive time in seconds


const char* mqtt_address = "103.115.255.11";
int mqtt_port = 1883;
const char* m_topic = "sensor/waterlevel";

unsigned long lastInActivity = 0;
unsigned long lastOutActivity = 0;
bool pingOutstanding = false;
unsigned long keepAlive = 15;  // seconds, adjust as needed
uint8_t mqtt_buffer[2000];


bool mqtt_custom_loop(WiFiClient* client, uint8_t* buffer, size_t bufferSize,
                      unsigned long& lastInActivity, unsigned long& lastOutActivity,
                      bool& pingOutstanding, uint16_t keepAlive,
                      void (*mqtt_callback)(char*, uint8_t*, unsigned int));




void connectToWiFi() {
  WiFi.begin("Devloper", "Devloper12345");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
}

bool mqtt_custom_subscribe(WiFiClient& client, const char* topic, uint16_t packet_id = 1) {
  uint16_t topic_len = strlen(topic);
  uint16_t remaining_len = 2 + 2 + topic_len + 1;  // packet_id + topic header + topic + QoS

  uint8_t buffer[128];
  int i = 0;

  // Fixed header
  buffer[i++] = 0x82;  // SUBSCRIBE packet type + flags
  buffer[i++] = remaining_len;

  // Variable header (packet ID)
  buffer[i++] = (packet_id >> 8) & 0xFF;
  buffer[i++] = packet_id & 0xFF;

  // Payload: topic + QoS
  buffer[i++] = (topic_len >> 8) & 0xFF;
  buffer[i++] = topic_len & 0xFF;

  memcpy(&buffer[i], topic, topic_len);
  i += topic_len;

  buffer[i++] = 0x00;  // QoS 0

  // Send raw bytes
  return client.write(buffer, i) == i;
}

void connectToMQTT() {
    client.connect(mqtt_address, mqtt_port);

  if (client.connected()) {
    Serial.print("Connecting to MQTT...");

    uint8_t connect_buf[128];
    int connect_len = mqtt_connect_packet(connect_buf, "myClientID", "", "");
    uint8_t mqttBuffer[256];
    bool ok = mqtt_custom_connect(&client, mqttBuffer, sizeof(mqttBuffer),
                                  "esp32-client", "", "", true, 15);

    // if (client.write(connect_buf, connect_len)) {
    //   Serial.println("connected");
    //   delay(2000);

    // } else {
    //   Serial.print("failed, rc=");
    //   // Serial.print(client.state());
    //   delay(2000);
    // }

    mqtt_custom_subscribe(client, "sensor/waterlevel", 10);
    mqtt_custom_subscribe(client, "sensor/test", 10);
  }
}

void setup() {
  Serial.begin(115200);
  connectToWiFi();
  // client.connect(mqtt_address, mqtt_port);
  connectToMQTT();
}

void loop() {
  if (!client.connected()) {
    Serial.println("MQTT not connected, reconnecting...");
    connectToMQTT();
  } else {
    mqtt_custom_loop(&client, mqtt_buffer, sizeof(mqtt_buffer),
                     lastInActivity, lastOutActivity,
                     pingOutstanding, keepAlive, mqtt_callback);
  }
}
