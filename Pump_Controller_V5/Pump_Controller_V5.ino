
#include <SPI.h>
#include <LoRa.h>
#include <ArduinoJson.h>

SPIClass SPI_2(2);

#define SS              PA15
#define RST             PA0
#define DI0             PA1

#define OnRelay         PA7
#define OffRelay        PA6
#define DetectRelay     PC14
#define OnLED           PA2
#define OffLED          PA5
#define ForbidLED       PB11

bool isRelayOn = false;
bool running_Timer_Count = false;
bool restart_Timer_Count = false;
bool terget_reach = false;


bool interruptFlag = false;

String manual_start = "";
bool online_start = false;
bool Schedule = false;
bool erase_timer = false;
int running_Time = 0;
int restart_Timer = 0;
int _restart_Timer = 0;
int received_Timer = 0;
bool manual_state = false;
bool command = 0;


struct {
  bool pumpState;




} payload;



volatile uint32_t seconds = 0;
volatile uint32_t minutes = 0;
volatile uint32_t hours = 0;

unsigned long lastSendTime = 0;
unsigned long sendInterval = 5000;


unsigned long previous_clock_Millis = 0;
const unsigned long clock_interval = 1000; // 1 second



void loop() {
  unsigned long currentTime = millis();
  if (currentTime - lastSendTime > sendInterval) {
    lastSendTime = currentTime;
    sendData();
    Serial.print("command: ");
    Serial.println(command);
    Serial.print("State: ");
    Serial.println(isRelayOn);
    Serial.print("relay pin: "); Serial.println(digitalRead(DetectRelay));
  }

  receiveData();
  Manual();
  if (command == 1 && !isRelayOn)
  {
    pumpOn();
  }
  else if (command == 0  && !digitalRead(DetectRelay))
  {
    pumpOff();
  }

}
