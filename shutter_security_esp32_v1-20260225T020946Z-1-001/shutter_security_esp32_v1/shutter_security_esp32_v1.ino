#include "SPIFFS.h"
#include  <SPI.h>
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include <WebSocketsClient_Generic.h>
#include <WiFi.h>
#include "RF24.h"

#define WIFI
#define gsmSerial Serial2

// Global Mutex handle
SemaphoreHandle_t xMutex;
TaskHandle_t tcpReadTaskHandle = NULL;
// ----------------- CONFIG -----------------
const char* tcpHost = "192.168.1.1";
const int tcpPort = 80;

// Use your server host/IP
const char* SERVER_IP  = "175.29.169.227";

// If your app runs on 3001, keep 3001. If it runs on 3000, change both to 3000.
const int HTTP_PORT = 3001;
const int MQTT_PORT = 1883;
const int TCP_PORT  = 1885;
const int WS_PORT   = 3001;


// ----------------- FLAGS -----------------
bool wifiConnected = false;
bool gsmConnected = false;
bool tcpConnected = false;
bool alreadyConnected = false;
// ----------------- WIFI TCP -----------------
WiFiClient wifiClient;
WebSocketsClient webSocket;

byte GSM_POWER   = 2;
byte TRIGGER     = 33;
byte PAIR_PIN    = 32;//  peer=9=m(D3),   
byte BUZZER      = 21;
//byte PIR_SENSOR  = 22;
byte PIZO_SENSOR = 34;
byte BATTERY_IN  = 35;
byte BAT_RED     = 18;
byte BAT_GREEN   = 5;
byte NET_RED     = 4;
byte NET_BLUE    = 15;
byte PAIR_LED    = 19;


//NRF variables=========================
RF24 radio(12, 14, 26, 25, 27);
//RF24(uint16_t _cepin, uint16_t _cspin, uint16_t sck=-1, uint16_t miso=-1, uint16_t mosi=-1);
  
/*
 * pipe 0 ===>> sending pair command
 * pipe 1 ===>> receive node 1 data / receive pair response
 * pipe 2 ===>> receive node 2 data
 * pipe 3 ===>> receive node 3 data
 * pipe 4 ===>> receive node 4 data
 * pipe 5 ===>> N/A
 * 
 * pair command PRQ-12345-1
 * pair response PRQA-12345-1
*/

//const uint64_t addresses[4];
const uint64_t peer_pipe_tx = 0xA120B1202;
const uint64_t peer_pipe_rx = 0xC120D1202;

byte node_list[4] = {9, 9, 9, 9};
//device info============================
String dev_pass = "123456";
String num1 = "";
String num2 = "";
String num3 = "";
String dev_sim = "";
String imei = "";
String device_status = "";
int battery = 0;
byte trigger_type = 0; //1 = main trigger, 2 = another trigger

//GSM variables==========================
String smsSIMNumber; 
uint8_t answer = 0;
char aux_str[50];
String signal_;

//button variables======================
volatile unsigned long DebounceTimer1;
volatile int ButtonPressed1;
volatile unsigned int delayTime1 = 50;
volatile unsigned int delayRepeatTime1 = 15;
volatile byte state1 = LOW;
unsigned long lastInterrupt1;

volatile unsigned long DebounceTimer2;
volatile int ButtonPressed2;
volatile unsigned int delayTime2 = 50;
volatile unsigned int delayRepeatTime2 = 500;
volatile byte state2 = HIGH;
unsigned long lastInterrupt2;

//Time Variables=========================
unsigned long last_sms_check;
unsigned long pre_alarm_timer;
unsigned long last_call_time;
unsigned long gsmReady_time;
unsigned long last_ss_check;
unsigned long button_press_timer;
unsigned long last_battery_check;


//INTERVALS in second====================
uint16_t call_interval = 180; //3min
uint16_t gsm_interval = 16;
uint16_t ss_check_interval = 5; //5min
uint16_t battery_check_interval = 3; //5min
uint16_t call_check_interval = 15; //5min


//FLAGS==================================
bool device_not_ready = false;
bool alarm_on = false;
bool pre_trigger_flag = false;
bool trigger_armed = false;
bool gsmReady_flag = false;
bool gsm_turning_on = false;
bool sms_alart = false;
bool pair_mode = false;
bool reset_func = false;

//NRF functions==========================
void setup_nrf();
void nrf_listening_mode();
bool nrf_peer_setup();
uint64_t stringToUint_64(char* value);
int stringToHexInt(char value);

//GSM call functions=====================
bool check_for_call();
bool call_number(String number);
bool setup_gsm();
bool get_number(String& s);
bool get_IMEI(String& s);
void check_signal();

//GSM sms functions======================
int8_t deleteSMS(byte smsNo);
int8_t sendReturnSms(char *message);
int8_t send_Sms(String message, String number);
int8_t sendATcommand(char* ATcommand, char* expected_answer1, unsigned int timeout);
int checkSMSToConfigure();

//SPIFFS=================================
void format();
void listAllFiles();
void fileCount();
bool read_dev_data();
bool update_dev_data();
bool check_dev_sim();
bool set_dev_sim();
bool set_node_list();
bool read_node_list();

//MISC===================================
void gsmOn();
void gsmOff();
void restartGSM();
int check_battery();
void arm_trig();
void disarm_trig();
bool drill_detection();
//void pair_func1();
//void pair_func2();
void beep();
void long_beep();
void activate_alarm();
void deactivate_alarm();
void pair_led_blink();
void network_led_red(bool state);
void network_led_blue(bool state);
void battery_led_red(bool state);
void battery_led_green(bool state);

// connectivity
void webSocketEvent( WStype_t  type, uint8_t * payload, const size_t& length);










//
