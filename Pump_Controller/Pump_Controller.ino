//#include <SPI.h>
#include <LoRa.h>
#include <ArduinoJson.h>
StaticJsonDocument<200> jsonDoc;

//SPIClass SPI_2(2);

#define SS PA15
#define RST PA0
#define DI0 PA1

#define OnRelay PA7
#define OffRelay PA6
#define DetectRelay PC14
#define OnLED PA2
#define OffLED PA5
#define ForbidLED PB11

#define MOTOR_OFF_RESET_TIME 60 //sec  AS needed
#define SEND_INTERVAL 5000 // ms

#define DEBUG

typedef struct {
  bool pumpState;
  uint32_t pumpRunningTimeInterval;
  uint32_t manualRunningTimeInterval;
  uint32_t pumpResetTimeInterval;
  String manualStart;
  bool manualState;
} payload;
payload sentData;

volatile uint32_t pumpStartTime = 0;
volatile uint32_t manualStartTime = 0;

volatile uint32_t nextOnInterval = 0;
volatile uint32_t receivedTimer = 0;
volatile uint32_t lastSendTime = 0;
volatile uint32_t motorNextOnTimeValue = 0;

const char* command;
#if defined(DEBUG)
bool  debug = true;
#endif


void loop() {
  unsigned long currentTime = millis();
  if (currentTime - lastSendTime > SEND_INTERVAL) {
    lastSendTime = currentTime;
    sendData();
    //    Serial.print("command: ");
    //    Serial.print(command);
    //    Serial.print(" ||  Pump State: ");
    //    Serial.print(sentData.pumpState);
    //    Serial.print(" || Relay State: ");
    //    Serial.println(sentData.manualState);
  } else {

#if defined(DEBUG)
    if (debug)receiveData();
    manual();
#else
    receiveData();
    manual();
#endif


    if ((millis() / 1000) > receivedTimer + pumpStartTime && receivedTimer > 0) {  // pump off after MOTOR_ON_TIME
      if (sentData.pumpState) {
        nextOnInterval = millis() / 1000;
        pumpOff();
      }
    }

    if (pumpStartTime != 0 ) {
      // incriment pump time
      sentData.pumpRunningTimeInterval = (millis() / 1000) - pumpStartTime;  // start timer
    }

    if (nextOnInterval != 0) {
      if (((millis() / 1000) - nextOnInterval) >= MOTOR_OFF_RESET_TIME) {
        nextOnInterval = 0;
        sentData.pumpResetTimeInterval = 0;
      } else {
        sentData.pumpResetTimeInterval = MOTOR_OFF_RESET_TIME - ((millis() / 1000) - nextOnInterval);  // incriment pump reset time
      }
    }

  }
}
